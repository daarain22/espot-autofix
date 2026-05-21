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

#ifndef RBA_GTM_IFX_DEV3_H
#define RBA_GTM_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_GTM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module GTM on TC27xA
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
} rba_Reg_GTM_Cmu_Clk_tst;

typedef struct
{
    volatile uint32 ADDR;
    volatile uint32 DEST;
} rba_Reg_GTM_Brc_Src_tst;

typedef struct
{
    volatile uint32 CTRL;
    volatile uint32 FLT_RE;
    volatile uint32 FLT_FE;
    volatile uint32 TDU;
    volatile uint32 GPR0;
    volatile uint32 GPR1;
    volatile uint32 CNT;
    volatile uint32 CNTS;
    volatile uint32 IRQ_NOTIFY;
    volatile uint32 IRQ_EN;
    volatile uint32 IRQ_FORCINT;
    volatile uint32 IRQ_MODE;
    volatile uint32 RESERVED[20];
} rba_Reg_GTM_Tim_Channel_tst;

typedef struct
{
    rba_Reg_GTM_Tim_Channel_tst    CH[8];
    volatile uint32 RST;
    volatile uint32 RESERVED[255];
} rba_Reg_GTM_Tim_tst;

typedef struct
{
    volatile uint32 GLB_CTRL;
    volatile uint32 ENDIS_CTRL;
    volatile uint32 ENDIS_STAT;
    volatile uint32 ACT_TB;
    volatile uint32 OUTEN_CTRL;
    volatile uint32 OUTEN_STAT;
    volatile uint32 FUPD_CTRL;
    volatile uint32 INT_TRIG;
    volatile uint32 RESERVED[8];
} rba_Reg_GTM_Trig_Con_tst;

typedef struct
{
    volatile uint32 CTRL;
    volatile uint32 CN0;
    volatile uint32 CM0;
    volatile uint32 SR0;
    volatile uint32 CM1;
    volatile uint32 SR1;
    volatile uint32 STAT;
    volatile uint32 IRQ_NOTIFY;
    volatile uint32 IRQ_EN;
    volatile uint32 IRQ_FORCINT;
    volatile uint32 IRQ_MODE;
    volatile uint32 RESERVED[5];
} rba_Reg_GTM_Tom_Channel_tst;

typedef struct
{
    rba_Reg_GTM_Trig_Con_tst       TGC[2];
    rba_Reg_GTM_Tom_Channel_tst    CH[16];
    volatile uint32 RESERVED[224];
} rba_Reg_GTM_Tom_tst;

typedef struct
{
    volatile uint32 CTRL;
    volatile uint32 STAT;
    volatile uint32 RDADDR;
    volatile uint32 CN0;
    volatile uint32 CM0;
    volatile uint32 SR0;
    volatile uint32 CM1;
    volatile uint32 SR1;
    volatile uint32 IRQ_NOTIFY;
    volatile uint32 IRQ_EN;
    volatile uint32 IRQ_FORCINT;
    volatile uint32 IRQ_MODE;
    volatile uint32 RESERVED[20];
} rba_Reg_GTM_Atom_Channel_tst;

typedef struct
{
    rba_Reg_GTM_Trig_Con_tst       AGC;
    volatile uint32 RESERVED0[16];
    rba_Reg_GTM_Atom_Channel_tst   CH[8];
    volatile uint32 RESERVED1[224];
} rba_Reg_GTM_Atom_tst;

typedef struct
{
    volatile uint32 ARU_RD[8];
    volatile uint32 STR_CFG[8];
} rba_Reg_GTM_F2a_Ch_tst;

typedef struct
{
    rba_Reg_GTM_F2a_Ch_tst         CH;
    volatile uint32 ENABLE;
} rba_Reg_GTM_F2a_tst;
typedef struct
{
    volatile uint32 BUF_ACC;
    volatile uint32 RESERVED[3];
} rba_Reg_GTM_Afd_Ch_tst;

typedef struct
{
    rba_Reg_GTM_Afd_Ch_tst         CH[8];
} rba_Reg_GTM_Afd_tst;

typedef struct
{
    volatile uint32 CTRL;
    volatile uint32 END_ADDR;
    volatile uint32 START_ADDR;
    volatile uint32 UPPER_WM;
    volatile uint32 LOWER_WM;
    volatile uint32 STATUS;
    volatile uint32 FILL_LEVEL;
    volatile uint32 RESERVED[1];
} rba_Reg_GTM_Fifo_Channel_tst;

typedef struct
{
    volatile uint32 WR_PTR;
    volatile uint32 RD_PTR;
    volatile uint32 RESERVED[6];
} rba_Reg_GTM_Fifo_Channel_Wrrd_tst;

typedef struct
{
    volatile uint32 IRQ_NOTIFY;
    volatile uint32 IRQ_EN;
    volatile uint32 IRQ_FORCINT;
    volatile uint32 IRQ_MODE;
    volatile uint32 RESERVED[4];
} rba_Reg_GTM_Fifo_Channel_Irq_tst;

typedef struct
{
    rba_Reg_GTM_Fifo_Channel_tst      CTRL[8];
    rba_Reg_GTM_Fifo_Channel_Wrrd_tst PTR[8];
    rba_Reg_GTM_Fifo_Channel_Irq_tst  IRQ [8];
} rba_Reg_GTM_Fifo_tst;

typedef struct
{
    volatile uint32 CTRL;
    volatile uint32 PC;
    volatile uint32 R0;
    volatile uint32 R1;
    volatile uint32 R2;
    volatile uint32 R3;
    volatile uint32 R4;
    volatile uint32 R5;
    volatile uint32 R6;
    volatile uint32 R7;
    volatile uint32 ACB;
    volatile uint32 IRQ_NOTIFY;
    volatile uint32 IRQ_EN;
    volatile uint32 IRQ_FORCINT;
    volatile uint32 IRQ_MODE;
    volatile uint32 RESERVED[17];
} rba_Reg_GTM_Mcs_Channel_tst;

/* Multiplicity of MCS resources depends on device type and implementation by semic. supplier.
   So, these values will be defined by GTM BSW configuration.
   These values acc. to reference model spec. */

#define GTM_MCSRAM_GAP     7931        /* length of gap between MCS[n]-register area to MCS[n]-RAM area */
#define GTM_MCSRAM_LEN  1536    /* length of whole MCS RAM in longs; depends on host variant */
#define GTM_MCS_GAP     6656   /* length of gap between MCS[n]-RAM area to MCS[n+1] */

typedef struct
{
    rba_Reg_GTM_Mcs_Channel_tst    CH[8];
    volatile uint32 CTRL;
    volatile uint32 CTRG;
    volatile uint32 STRG;
    volatile uint32 RST;
    volatile uint32 ERR;
    volatile uint32 RESERVED0[GTM_MCSRAM_GAP];
    volatile uint32 MEM[GTM_MCSRAM_LEN];
    volatile uint32 RESERVED1[GTM_MCS_GAP];
} rba_Reg_GTM_Mcs_tst;

typedef struct
{
    volatile uint32 INLCON;
    volatile uint32 INHCON;
} rba_Reg_GTM_Msc_InputReg_tst;

typedef struct
{
    volatile uint32 CON[4];
} rba_Reg_GTM_Msc_SetReg_tst;

/* C-structure definition for hardware module */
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
    volatile uint32 RESERVED0[4];                                    //[0xF0100020...0xF010002F] : reserved space
    volatile uint32 BRIDGE_MODE;                                     //[0xF0100030] : GTM to SPB BRIDGE MODE
    volatile uint32 BRIDGE_PTR1;                                     //[0xF0100034] : GTM to SPB BRIDGE PTR1
    volatile uint32 BRIDGE_PTR2;                                     //[0xF0100038] : GTM to SPB BRIDGE PTR2
    volatile uint32 RESERVED1[1];                                    //[0xF010003C...0xF010003F] : reserved space
    volatile uint32 MAP_CTRL;                                        //[0xF0100040] : MAP Control Register
    volatile uint32 RESERVED2[15];                                   //[0xF0100044...0xF010007F] : reserved space
    volatile uint32 MCFG_CTRL;                                       //[0xF0100080] : Memory Layout Configuration Register
    volatile uint32 RESERVED3[31];                                   //[0xF0100084...0xF01000FF] : reserved space
    volatile uint32 TBU_CHEN;                                        //[0xF0100100] : TBU Global Channel Enable Register
    volatile uint32 TBU_CH0_CTRL;                                    //[0xF0100104] : TBU Channel 0 Control Register
    volatile uint32 TBU_CH0_BASE;                                    //[0xF0100108] : TBU Channel 0 Base Register
    volatile uint32 TBU_CH1_CTRL;                                    //[0xF010010C] : TBU Channel 1 Control Register
    volatile uint32 TBU_CH1_BASE;                                    //[0xF0100110] : TBU Channel 1 Base Register
    volatile uint32 TBU_CH2_CTRL;                                    //[0xF0100114] : TBU Channel 2 Control Register
    volatile uint32 TBU_CH2_BASE;                                    //[0xF0100118] : TBU Channel 2 Base Register
    volatile uint32 RESERVED4[25];                                   //[0xF010011C...0xF010017F] : reserved space
    volatile uint32 MON_STATUS;                                      //[0xF0100180] : Monitor Status Register
    volatile uint32 MON_ACTIVITY_0;                                  //[0xF0100184] : Monitor Activity Register 0
    volatile uint32 RESERVED5[30];                                   //[0xF0100188...0xF01001FF] : reserved space
    volatile uint32 CMP_EN;                                          //[0xF0100200] : CMP Comparator Enable Register
    volatile uint32 CMP_IRQ_NOTIFY;                                  //[0xF0100204] : CMP Event Notification Register
    volatile uint32 CMP_IRQ_EN;                                      //[0xF0100208] : CMP Interrupt Enable Register
    volatile uint32 CMP_IRQ_FORCINT;                                 //[0xF010020C] : CMP Interrupt Force Register
    volatile uint32 CMP_IRQ_MODE;                                    //[0xF0100210] : CMP IRQ Mode Configuration Register
    volatile uint32 RESERVED6[27];                                   //[0xF0100214...0xF010027F] : reserved space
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
    volatile uint32 RESERVED7[19];                                   //[0xF01002B4...0xF01002FF] : reserved space
    rba_Reg_GTM_Cmu_Clk_tst        CMU;
    volatile uint32 RESERVED8[47];                                   //[0xF0100344...0xF01003FF] : reserved space
    rba_Reg_GTM_Brc_Src_tst        BRC_SRC[12];
    volatile uint32 BRC_IRQ_NOTIFY;                                  //[0xF0100460] : BRC Interrupt Notification Register
    volatile uint32 BRC_IRQ_EN;                                      //[0xF0100464] : BRC Interrupt Enable Register
    volatile uint32 BRC_IRQ_FORCINT;                                 //[0xF0100468] : BRC_DEST_ERR Forcing Interrupt Register
    volatile uint32 BRC_IRQ_MODE;                                    //[0xF010046C] : BRC IRQ Mode Configuration Register
    volatile uint32 BRC_RST;                                         //[0xF0100470] : BRC Software Reset Register
    volatile uint32 RESERVED9[99];                                   //[0xF0100474...0xF01005FF] : reserved space
    volatile uint32 ICM_IRQG_0;                                      //[0xF0100600] : GTM Infrastructure Interrupt Group
    volatile uint32 ICM_IRQG_1;                                      //[0xF0100604] : GTM DPLL Interrupt Group
    volatile uint32 ICM_IRQG_2;                                      //[0xF0100608] : TIM Interrupt Group 0
    volatile uint32 RESERVED10[1];                                   //[0xF010060C...0xF010060F] : reserved space
    volatile uint32 ICM_IRQG_4;                                      //[0xF0100610] : MCS Interrupt Group 0
    volatile uint32 RESERVED11[1];                                   //[0xF0100614...0xF0100617] : reserved space
    volatile uint32 ICM_IRQG_6;                                      //[0xF0100618] : TOM Interrupt Group 0
    volatile uint32 ICM_IRQG_7;                                      //[0xF010061C] : ITOM Interrupt Group 1
    volatile uint32 RESERVED12[1];                                   //[0xF0100620...0xF0100623] : reserved space
    volatile uint32 ICM_IRQG_9;                                      //[0xF0100624] : ATOM Interrupt Group 0
    volatile uint32 ICM_IRQG_10;                                     //[0xF0100628] : ATOM Interrupt Group 1
    volatile uint32 RESERVED13[117];                                 //[0xF010062C...0xF01007FF] : reserved space
    volatile uint32 SPE0_CTRL_STAT;                                  //[0xF0100800] : SPE0 Control Status Register
    volatile uint32 SPE0_PAT;                                        //[0xF0100804] : SPE0 Input Pattern Definition Register
    volatile uint32 SPE0_OUT_PAT[8];                                 //[0xF0100808...0xF0100824] : SPE0 Output Definition Register r0
    volatile uint32 SPE0_OUT_CTRL;                                   //[0xF0100828] : SPE0 Output Control Register
    volatile uint32 SPE0_IRQ_NOTIFY;                                 //[0xF010082C] : SPE0 Interrupt Notification Register
    volatile uint32 SPE0_IRQ_EN;                                     //[0xF0100830] : SPE0 Interrupt Enable Register
    volatile uint32 SPE0_IRQ_FORCINT;                                //[0xF0100834] : SPE0 Interrupt Generation by Software
    volatile uint32 SPE0_IRQ_MODE;                                   //[0xF0100838] : SPE0 IRQ Mode Configuration Register
    volatile uint32 RESERVED14[17];                                  //[0xF010083C...0xF010087F] : reserved space
    volatile uint32 SPE1_CTRL_STAT;                                  //[0xF0100880] : SPE1 Control Status Register
    volatile uint32 SPE1_PAT;                                        //[0xF0100884] : SPE1 Input Pattern Definition Register
    volatile uint32 SPE1_OUT_PAT[8];                                 //[0xF0100888...0xF01008A4] : SPE1 Output Definition Register r0
    volatile uint32 SPE1_OUT_CTRL;                                   //[0xF01008A8] : SPE1 Output Control Register
    volatile uint32 SPE1_IRQ_NOTIFY;                                 //[0xF01008AC] : SPE1 Interrupt Notification Register
    volatile uint32 SPE1_IRQ_EN;                                     //[0xF01008B0] : SPE1 Interrupt Enable Register
    volatile uint32 SPE1_IRQ_FORCINT;                                //[0xF01008B4] : SPE1 Interrupt Generation by Software
    volatile uint32 SPE1_IRQ_MODE;                                   //[0xF01008B8] : SPE1 IRQ Mode Configuration Register
    volatile uint32 RESERVED15[465];                                 //[0xF01008BC...0xF0100FFF] : reserved space
    rba_Reg_GTM_Tim_tst            TIM[4];
    volatile uint32 RESERVED16[5120];                                //[0xF0102C04...0xF0107FFF] : reserved space
    rba_Reg_GTM_Tom_tst            TOM[3];
    volatile uint32 RESERVED17[3584];                                //[0xF010946C...0xF010CFFF] : reserved space
    rba_Reg_GTM_Atom_tst           ATOM[5];
    volatile uint32 RESERVED18[8704];                                //[0xF010F430...0xF0117FFF] : reserved space
    rba_Reg_GTM_F2a_tst            F2A[1];
    volatile uint32 RESERVED19[15];                                  //[0xF0118044...0xF011807F] : reserved space
    rba_Reg_GTM_Afd_tst            AFD[1];
    volatile uint32 RESERVED20[192];                                 //[0xF01180F4...0xF01183FF] : reserved space
    rba_Reg_GTM_Fifo_tst           FIFO[1];
    volatile uint32 RESERVED21[15936];                               //[0xF01186F0...0xF0127FFF] : reserved space
    volatile uint32 DPLL_CTRL[5];                                    //[0xF0128000...0xF0128010] : DPLL Control Register 0
    volatile uint32 DPLL_STATUS;                                     //[0xF0128014] : DPLL Status Register
    volatile uint32 DPLL_ACT_STA;                                    //[0xF0128018] : DPLL ACTION Status Register With Shadow Register
    volatile uint32 DPLL_OSW;                                        //[0xF012801C] : DPLL Offset And Switch Old/New Address Register
    volatile uint32 DPLL_AOSV_2;                                     //[0xF0128020] : DPLL Address Offset Register For APT In RAM Region 2
    volatile uint32 DPLL_APT;                                        //[0xF0128024] : DPLL Actual RAM Pointer to RAM Regions 2a, b and d
    volatile uint32 DPLL_APS;                                        //[0xF0128028] : DPLL Actual RAM Pointer to RAM Regions 1c1, 1c2 and 1c4
    volatile uint32 DPLL_APT_2C;                                     //[0xF012802C] : DPLL Actual RAM Pointer to RAM Region 2c
    volatile uint32 DPLL_APS_1C3;                                    //[0xF0128030] : DPLL Actual RAM Pointer to RAM Region 1c3
    volatile uint32 DPLL_NUTC;                                       //[0xF0128034] : DPLL Number of Recent TRIGGER Events Used for Calculations
    volatile uint32 DPLL_NUSC;                                       //[0xF0128038] : DPLL Number of Recent STATE Events Used for Calculations
    volatile uint32 DPLL_NTI_CNT;                                    //[0xF012803C] : DPLL Number of Active TRIGGER Events to Interrupt
    volatile uint32 DPLL_IRQ_NOTIFY;                                 //[0xF0128040] : DPLL Interrupt Notification Register
    volatile uint32 DPLL_IRQ_EN;                                     //[0xF0128044] : DPLL Interrupt Enable Register
    volatile uint32 DPLL_IRQ_FORCINT;                                //[0xF0128048] : DPLL Interrupt Force Register
    volatile uint32 DPLL_IRQ_MODE;                                   //[0xF012804C] : DPLL Interrupt Mode Register
    volatile uint32 DPLL_ID_PMTR[24];                                //[0xF0128050...0xF01280AC] : DPLL ID Information For Input Signal PMTR 0 Register
    volatile uint32 DPLL_INC_CNT1;                                   //[0xF01280B0] : DPLL Counter for Pulses for TBU_TS1 to be sent in Automatic End Mode
    volatile uint32 DPLL_INC_CNT2;                                   //[0xF01280B4] : DPLL Counter for Pulses for TBU_TS2 to be sent in Automatic End Mode when SMC=RMO=1
    volatile uint32 DPLL_APT_SYNC;                                   //[0xF01280B8] : DPLL Old RAM Pointer and Offset Value for TRIGGER
    volatile uint32 DPLL_APS_SYNC;                                   //[0xF01280BC] : DPLL Old RAM Pointer and Offset Value for STATE
    volatile uint32 TBU_TS0_T;                                       //[0xF01280C0] : DPLL TBU_TS0 Value at last TRIGGER Event
    volatile uint32 TBU_TS0_S;                                       //[0xF01280C4] : DPLL TBU_TS0 Value at last STATE Event
    volatile uint32 ADD_IN_LD1;                                      //[0xF01280C8] : DPLL Direct Load Input Value for SUB_INC1
    volatile uint32 ADD_IN_LD2;                                      //[0xF01280CC] : DPLL Direct Load Input Value for SUB_INC1
    volatile uint32 RESERVED22[12];                                  //[0xF01280D0...0xF01280FF] : reserved space
    volatile uint32 DPLL_TSA[24];                                    //[0xF0128100...0xF012815C] : Calculated Time Stamp For ACTION_i Register
    volatile uint32 DPLL_PSAC[24];                                   //[0xF0128160...0xF01281BC] : Calculated Position Value for ACTION_i Register
    volatile uint32 DPLL_ACB[6];                                     //[0xF01281C0...0xF01281D4] : Control Bits For Actions Register i
    volatile uint32 RESERVED23[9];                                   // [0xF01281D8...0xF01281fc] : reserved space
    volatile uint32 DPLL_RAM_INI;                                    // [0xF01281FC] : DPLL RAM Initatlisation Register
    volatile uint32 DPLL_RR1A[96];                                   // [0xF0128200...0xF012837C] : DPLL RAM A
    volatile uint32 RESERVED24[32];                                  // [0xF0128380...0xF01283BB] : reserved space
     //volatile uint32 DPLL_RAM_INI;        // [0xF01283BC] : DPLL RAM Initatlisation Register
     //volatile uint32 RESERVED25[16];    // [0xF01283C0...0xF01283FC] : reserved space
     /* DPLL_RR1B:  DPLL RAM B */
    volatile uint32 DPLL_TS_T;                                       // (0xF0128400 + 0x00000); &DPLL_RR1B = 0xF0128400
    volatile uint32 DPLL_TS_T_OLD;                                   // (0xF0128400 + 0x00004)
    volatile uint32 DPLL_FTV_T;                                      // (0xF0128400 + 0x00008)
    volatile uint32 Res_NMB_T_TAR;                                   // (0xF0128400 + 0x0000C)
    volatile uint32 DPLL_TS_S;                                       // (0xF0128400 + 0x00010)
    volatile uint32 DPLL_TS_S_OLD;                                   // (0xF0128400 + 0x00014)
    volatile uint32 DPLL_FTV_S;                                      // (0xF0128400 + 0x00018)
    volatile uint32 Res_NMB_S_TAR;                                   // (0xF0128400 + 0x0001C)
    volatile uint32 DPLL_THMI;                                       // (0xF0128400 + 0x00020)
    volatile uint32 DPLL_THMA;                                       // (0xF0128400 + 0x00024)
    volatile uint32 DPLL_THVAL;                                      // (0xF0128400 + 0x00028)
    volatile uint32 RESERVED26[1];                                   // [0xF01283C0...0xF012FFFF] : reserved space
    volatile uint32 DPLL_TOV;                                        // (0xF0128400 + 0x00030)
    volatile uint32 DPLL_TOV_S;                                      // (0xF0128400 + 0x00034)
    volatile uint32 DPLL_ADD_IN_CAL1;                                // (0xF0128400 + 0x00038)
    volatile uint32 DPLL_ADD_IN_CAL2;                                // (0xF0128400 + 0x0003C)
    volatile uint32 DPLL_MPVAL1;                                     // (0xF0128400 + 0x00040)
    volatile uint32 DPLL_MPVAL2;                                     // (0xF0128400 + 0x00044)
    volatile uint32 DPLL_NMB_T_TAR;                                  //[0xF0128448] : Target number of Trigger pulses
    volatile uint32 DPLL_NMB_T_TAR_OLD;                              //[0xF012844C] : Target number of Trigger pulses
    volatile uint32 DPLL_NMB_S_TAR;                                  //[0xF0128450] : Target number of State pulses
    volatile uint32 DPLL_NMB_S_TAR_OLD;                              //[0xF0128454] : Target number of State pulses
    volatile uint32 RESERVED27[2];                                   // (0xF0128400 + 0x00048...0x0005C)
    volatile uint32 DPLL_RCDT_TX;                                    // (0xF0128400 + 0x00060)
    volatile uint32 DPLL_RCDT_SX;                                    // (0xF0128400 + 0x00064)
    volatile uint32 DPLL_RCDT_TX_NOM;                                // (0xF0128400 + 0x00068)
    volatile uint32 DPLL_RCDT_SX_NOM;                                // (0xF0128400 + 0x0006C)
    volatile uint32 DPLL_RDT_T_ACTUAL;                               // (0xF0128400 + 0x00070)
    volatile uint32 DPLL_RDT_S_ACTUAL;                               // (0xF0128400 + 0x00074)
    volatile uint32 DPLL_DT_T_ACTUAL;                                // (0xF0128400 + 0x00078)
    volatile uint32 DPLL_DT_S_ACTUAL;                                // (0xF0128400 + 0x0007C)
    volatile uint32 DPLL_EDT_T;                                      // (0xF0128400 + 0x00080)
    volatile uint32 DPLL_MEDT_T;                                     // (0xF0128400 + 0x00084)
    volatile uint32 DPLL_EDT_S;                                      // (0xF0128400 + 0x00088)
    volatile uint32 DPLL_MEDT_S;                                     // (0xF0128400 + 0x0008C)
    volatile uint32 DPLL_CDT_TX;                                     // (0xF0128400 + 0x00090)
    volatile uint32 DPLL_CDT_SX;                                     // (0xF0128400 + 0x00094)
    volatile uint32 DPLL_CDT_TX_NOM;                                 // (0xF0128400 + 0x00098)
    volatile uint32 DPLL_CDT_SX_NOM;                                 // (0xF0128400 + 0x0009C)
    volatile uint32 DPLL_TLR;                                        // (0xF0128400 + 0x000A0)
    volatile uint32 DPLL_SLR;                                        // (0xF0128400 + 0x000A4)
    volatile uint32 RESERVED28[22];                                  // (0xF0128400 + 0x000A8...0x000FC)
    volatile uint32 DPLL_PDT_T[24];                                  // (0xF0128400 + 0x00100...0x0015C)
    volatile uint32 DPLL_PDT_S[24];                                  // (0xF0128400 + 0x00160...0x001BC)
    volatile uint32 DPLL_MLS1;                                       // (0xF0128400 + 0x001C0)
    volatile uint32 DPLL_MLS2;                                       // (0xF0128400 + 0x001C4)
    volatile uint32 DPLL_CNT_NUM_1;                                  // (0xF0128400 + 0x001C8)
    volatile uint32 DPLL_CNT_NUM_2;                                  // (0xF0128400 + 0x001CC)
    volatile uint32 DPLL_PVT;                                        // (0xF0128400 + 0x001D0)
    volatile uint32 RESERVED29[3];                                   // (0xF0128400 + 0x001D4...0x001DC)
    volatile uint32 DPLL_PSTC;                                       // (0xF0128400 + 0x001E0)
    volatile uint32 DPLL_PSSC;                                       // (0xF0128400 + 0x001E4)
    volatile uint32 DPLL_PSTM;                                       // (0xF0128400 + 0x001E8)
    volatile uint32 DPLL_PSTM_OLD;                                   // (0xF0128400 + 0x001EC)
    volatile uint32 DPLL_PSSM;                                       // (0xF0128400 + 0x001F0)
    volatile uint32 DPLL_PSSM_OLD;                                   // (0xF0128400 + 0x001F4)
    volatile uint32 DPLL_NMB_T;                                      // (0xF0128400 + 0x001F8)
    volatile uint32 DPLL_NMB_S;                                      // (0xF0128400 + 0x001FC)
     /* RR1C */
    volatile uint32 DPLL_RR1C[128];                                  // 0xF0128600
    volatile uint32 DPLL_RR1C_part2[128];                            // 0xF0128800
    volatile uint32 RESERVED30[3456];                                // 0xF0128A00...0xF012BFFC
     /* RR2 */
    volatile uint32 DPLL_RR2[2048];                                  // 0xF012C000...0xF012DFFC
    volatile uint32 RESERVED31[2048];                                // 0xF012E000...0xF012FFFC
    rba_Reg_GTM_Mcs_tst            MCS[4];
    volatile uint32 RESERVED32[48960];                               //[0xF0160414...0xF019FCFF] : reserved space
    volatile uint32 CLC;                                             //[0xF019FD00] : Clock Control Register
    volatile uint32 RESERVED33[3];                                   //[0xF019FD04...0xF019FD0F] : reserved space
    volatile uint32 TIMINSEL[4];                                     //[0xF019FD10...0xF019FD1C] : TIM0 Input Select Register
    volatile uint32 RESERVED34[4];                                   //[0xF019FD20...0xF019FD2F] : reserved space
    volatile uint32 TOUTSEL[15];                                     //[0xF019FD30...0xF019FD68] : Timer Output Select Register
    volatile uint32 RESERVED35[5];                                   //[0xF019FD6C...0xF019FD7F] : reserved space
    volatile uint32 DSADCINSEL1;                                     //[0xF019FD80] : DSADC Input Select 1 Register
    volatile uint32 DSADCINSEL2;                                     //[0xF019FD84] : DSADC Input Select 2 Register
    volatile uint32 DSADCOUTSEL00;                                   //[0xF019FD88] : DSADC Output Select 0 Register
    volatile uint32 RESERVED36[1];                                   //[0xF019FD8C...0xF019FD8F] : reserved space
    volatile uint32 DSADCOUTSEL10;                                   //[0xF019FD90] : DSADC Output Select 1 Register
    volatile uint32 RESERVED37[3];                                   //[0xF019FD94...0xF019FD9F] : reserved space
    volatile uint32 CANOUTSEL;                                       //[0xF019FDA0] : CAN Output Select Register
    volatile uint32 PSI5OUTSEL0;                                     //[0xF019FDA4] : PSI5 Output Select 0 Register
    volatile uint32 PSI5SOUTSEL;                                     //[0xF019FDA8] : PSI5-S Output Select Register
    volatile uint32 RESERVED38[1];                                   //[0xF019FDAC...0xF019FDAF] : reserved space
    volatile uint32 ADCTRIG0OUT0;                                    //[0xF019FDB0    : ADC Trigger 0 Output Select 0 Register
    volatile uint32 ADCTRIG0OUT1;                                    //[0xF019FDB4] : ADC Trigger 0 Output Select 1 Register
    volatile uint32 ADCTRIG1OUT0;                                    //[0xF019FDB8    : ADC Trigger 0 Output Select 0 Register
    volatile uint32 ADCTRIG1OUT1;                                    //[0xF019FDBC] : ADC Trigger 1 Output Select 0 Register
    volatile uint32 RESERVED39[1];                                   //[0xF019FDC0...0xF019FDC3]: Reserved Space
    volatile uint32 OTBU0T;                                          //[0xF019FDC4] : OCDS TBU0 Trigger Register
    volatile uint32 OTBU1T;                                          //[0xF019FDC8] : OCDS TBU1 Trigger Register
    volatile uint32 OTBU2T;                                          //[0xF019FDCC] : OCDS TBU2 Trigger Register
    volatile uint32 OTSS;                                            //[0xF019FDD0] : OCDS Trigger Set Select Register
    volatile uint32 OTSC0;                                           //[0xF019FDD4] : OCDS Trigger Set Control 0 Register
    volatile uint32 OTSC1;                                           //[0xF019FDD8] : OCDS Trigger Set Control 1 Register
    volatile uint32 ODA;                                             //[0xF019FDDC] : OCDS Debug Access Register
    volatile uint32 RESERVED40[2];                                   //[0xF019FDE0...0xF019FDE7] : reserved space
    volatile uint32 OCS;                                             //[0xF019FDE8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF019FDEC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF019FDF0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF019FDF4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF019FDF8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF019FDFC] : Access Enable Register 0
    volatile uint32 RESERVED41[64];                                  //[0xF019FE00...0xF019FEFF] : reserved space
    rba_Reg_GTM_Msc_SetReg_tst     MSCSET[4];
    volatile uint32 RESERVED42[8];                                   //[0xF019FF40...0xF019FF5F] : reserved space
    rba_Reg_GTM_Msc_InputReg_tst   MSC[2];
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

/* RBA_REG_GTM_REV_YEAR (r) */
#define RBA_REG_GTM_REV_YEAR_POS                                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_REV_YEAR_LEN                                           RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_REV_NO (r) */
#define RBA_REG_GTM_REV_NO_POS                                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_REV_NO_LEN                                             RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_MINOR (r) */
#define RBA_REG_GTM_REV_MINOR_POS                                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_REV_MINOR_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_MAJOR (r) */
#define RBA_REG_GTM_REV_MAJOR_POS                                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_REV_MAJOR_LEN                                          RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE0 (r) */
#define RBA_REG_GTM_REV_DEV_CODE0_POS                                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_REV_DEV_CODE0_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE1 (r) */
#define RBA_REG_GTM_REV_DEV_CODE1_POS                                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_REV_DEV_CODE1_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_REV_DEV_CODE2 (r) */
#define RBA_REG_GTM_REV_DEV_CODE2_POS                                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_REV_DEV_CODE2_LEN                                      RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_RST_RST (w) */
#define RBA_REG_GTM_RST_RST_POS                                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_RST_RST_LEN                                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CTRL_RF_PROT (rw) */
#define RBA_REG_GTM_CTRL_RF_PROT_POS                                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CTRL_RF_PROT_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CTRL_TO_MODE (rw) */
#define RBA_REG_GTM_CTRL_TO_MODE_POS                                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CTRL_TO_MODE_LEN                                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CTRL_TO_VAL (rw) */
#define RBA_REG_GTM_CTRL_TO_VAL_POS                                        RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CTRL_TO_VAL_LEN                                        RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR (r) */
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_ADDR_LEN                               RBA_REG_GTM_UL(20)

/* RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0 (r) */
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_AEI_ADDR_XPT_TO_W1R0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT (rwh) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_TO_XPT_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR (rwh) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_ADDR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR (rwh) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_IM_ADDR_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE (rwh) */
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_IRQ_NOTIFY_AEI_USP_BE_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEI_TO_XPT_IRQ_EN (rw) */
#define RBA_REG_GTM_IRQ_EN_AEI_TO_XPT_IRQ_EN_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_EN_AEI_TO_XPT_IRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEI_USP_ADDR_IRQ_EN (rw) */
#define RBA_REG_GTM_IRQ_EN_AEI_USP_ADDR_IRQ_EN_POS                         RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_IRQ_EN_AEI_USP_ADDR_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEI_IM_ADDR_IRQ_EN (rw) */
#define RBA_REG_GTM_IRQ_EN_AEI_IM_ADDR_IRQ_EN_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_IRQ_EN_AEI_IM_ADDR_IRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_EN_AEI_USP_BE_IRQ_EN (rw) */
#define RBA_REG_GTM_IRQ_EN_AEI_USP_BE_IRQ_EN_POS                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_IRQ_EN_AEI_USP_BE_IRQ_EN_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_TO_XPT (w) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_TO_XPT_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_TO_XPT_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_ADDR (w) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_ADDR_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_ADDR_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_IM_ADDR (w) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_IM_ADDR_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_IM_ADDR_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_BE (w) */
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_BE_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_IRQ_FORCINT_TRG_AEI_USP_BE_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_IRQ_MODE_IRQ_MODE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_IRQ_MODE_IRQ_MODE_LEN                                  RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_BRIDGE_MODE_BRG_MODE (rw) */
#define RBA_REG_GTM_BRIDGE_MODE_BRG_MODE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_MODE_BRG_MODE_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP (rw) */
#define RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR (r) */
#define RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRIDGE_MODE_MODE_UP_PGR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL (rwh) */
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_OVL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BRG_RST (w) */
#define RBA_REG_GTM_BRIDGE_MODE_BRG_RST_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_BRIDGE_MODE_BRG_RST_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT (r) */
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT_POS                               RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_BRIDGE_MODE_BUFF_DPT_LEN                               RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR (r) */
#define RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_PTR1_NEW_TRAN_PTR_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR (r) */
#define RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRIDGE_PTR1_FIRST_RSP_PTR_LEN                          RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR (r) */
#define RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRIDGE_PTR1_TRAN_IN_PGR_LEN                            RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR (r) */
#define RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_BRIDGE_PTR1_ABT_TRAN_PGR_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_BRIDGE_PTR1_FBC (r) */
#define RBA_REG_GTM_BRIDGE_PTR1_FBC_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_BRIDGE_PTR1_FBC_LEN                                    RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY (r) */
#define RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_BRIDGE_PTR1_RSP_TRAN_RDY_LEN                           RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2 (r) */
#define RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRIDGE_PTR2_TRAN_IN_PGR2_LEN                           RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MAP_CTRL_TSEL (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSEL_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MAP_CTRL_TSEL_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_SSL (rw) */
#define RBA_REG_GTM_MAP_CTRL_SSL_POS                                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MAP_CTRL_SSL_LEN                                       RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_EN (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_EN_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_DLD (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_DLD_POS                                 RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_DLD_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_I0V (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I0V_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I0V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_I1V (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I1V_POS                                 RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I1V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP0_I2V (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I2V_POS                                 RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MAP_CTRL_TSPP0_I2V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_EN (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_EN_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_EN_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_DLD (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_DLD_POS                                 RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_DLD_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_I0V (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I0V_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I0V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_I1V (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I1V_POS                                 RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I1V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MAP_CTRL_TSPP1_I2V (rw) */
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I2V_POS                                 RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MAP_CTRL_TSPP1_I2V_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCFG_CTRL_MEM0 (rw) */
#define RBA_REG_GTM_MCFG_CTRL_MEM0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCFG_CTRL_MEM0_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCFG_CTRL_MEM1 (rw) */
#define RBA_REG_GTM_MCFG_CTRL_MEM1_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCFG_CTRL_MEM1_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCFG_CTRL_MEM2 (rw) */
#define RBA_REG_GTM_MCFG_CTRL_MEM2_POS                                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCFG_CTRL_MEM2_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCFG_CTRL_MEM3 (rw) */
#define RBA_REG_GTM_MCFG_CTRL_MEM3_POS                                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCFG_CTRL_MEM3_LEN                                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CHEN_ENDIS_CH0 (rw) */
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH0_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CHEN_ENDIS_CH1 (rw) */
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH1_POS                                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH1_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CHEN_ENDIS_CH2 (rw) */
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH2_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TBU_CHEN_ENDIS_CH2_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES (rw) */
#define RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC (rw) */
#define RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TBU_CH0_BASE_BASE (rw) */
#define RBA_REG_GTM_TBU_CH0_BASE_BASE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH0_BASE_BASE_LEN                                  RBA_REG_GTM_UL(27)

/* RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE (rw) */
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC (rw) */
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TBU_CH1_BASE_BASE (rw) */
#define RBA_REG_GTM_TBU_CH1_BASE_BASE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH1_BASE_BASE_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE (rw) */
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC (rw) */
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC_LEN                            RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TBU_CH2_BASE_BASE (rw) */
#define RBA_REG_GTM_TBU_CH2_BASE_BASE_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_CH2_BASE_BASE_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU0 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU0_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU1 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU1_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU2 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU2_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU3 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU3_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU3_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU4 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU4_POS                                RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU4_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU5 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU5_POS                                RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU5_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU6 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU6_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU6_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMU7 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMU7_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_STATUS_ACT_CMU7_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX0 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX0_POS                              RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX0_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX1 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX1_POS                              RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX1_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX2 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX2_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX2_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX3 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX3_POS                              RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX3_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_ACT_CMUFX4 (rwh) */
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX4_POS                              RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_STATUS_ACT_CMUFX4_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_CMP_ERR (r) */
#define RBA_REG_GTM_MON_STATUS_CMP_ERR_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_STATUS_CMP_ERR_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS0_ERR (r) */
#define RBA_REG_GTM_MON_STATUS_MCS0_ERR_POS                                RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_STATUS_MCS0_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS1_ERR (r) */
#define RBA_REG_GTM_MON_STATUS_MCS1_ERR_POS                                RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_STATUS_MCS1_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS2_ERR (r) */
#define RBA_REG_GTM_MON_STATUS_MCS2_ERR_POS                                RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_STATUS_MCS2_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_STATUS_MCS3_ERR (r) */
#define RBA_REG_GTM_MON_STATUS_MCS3_ERR_POS                                RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_STATUS_MCS3_ERR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_0_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3_POS                             RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5_POS                             RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6_POS                             RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_1_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0_POS                             RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1_POS                             RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2_POS                             RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3_POS                             RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5_POS                             RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6_POS                             RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7_POS                             RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_2_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0_POS                             RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1_POS                             RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2_POS                             RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3_POS                             RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4_POS                             RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5_POS                             RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6_POS                             RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7 (rwh) */
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7_POS                             RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_MON_ACTIVITY_0_MCA_3_7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC0_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC0_EN_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_EN_ABWC0_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC1_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC1_EN_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_EN_ABWC1_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC2_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC2_EN_POS                                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_EN_ABWC2_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC3_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC3_EN_POS                                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_EN_ABWC3_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC4_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC4_EN_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_EN_ABWC4_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC5_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC5_EN_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_EN_ABWC5_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC6_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC6_EN_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_EN_ABWC6_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC7_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC7_EN_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_EN_ABWC7_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC8_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC8_EN_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_EN_ABWC8_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC9_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC9_EN_POS                                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_EN_ABWC9_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC10_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC10_EN_POS                                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_EN_ABWC10_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_ABWC11_EN (rw) */
#define RBA_REG_GTM_CMP_EN_ABWC11_EN_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_EN_ABWC11_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC0_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC0_EN_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_EN_TBWC0_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC1_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC1_EN_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_EN_TBWC1_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC2_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC2_EN_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_EN_TBWC2_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC3_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC3_EN_POS                                    RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_EN_TBWC3_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC4_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC4_EN_POS                                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_EN_TBWC4_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC5_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC5_EN_POS                                    RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_EN_TBWC5_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC6_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC6_EN_POS                                    RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_EN_TBWC6_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC7_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC7_EN_POS                                    RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_EN_TBWC7_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC8_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC8_EN_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_EN_TBWC8_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC9_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC9_EN_POS                                    RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_EN_TBWC9_EN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC10_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC10_EN_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_EN_TBWC10_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_EN_TBWC11_EN (rw) */
#define RBA_REG_GTM_CMP_EN_TBWC11_EN_POS                                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_CMP_EN_TBWC11_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3_POS                               RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC4_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC5_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6_POS                               RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC6_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7_POS                               RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC7_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8_POS                               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC8_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC9_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10_POS                              RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC10_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11_POS                              RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_ABWC11_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC0_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1_POS                               RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC1_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2_POS                               RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC2_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3_POS                               RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC3_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC4_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5_POS                               RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC5_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC6_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC7_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC8_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9_POS                               RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC9_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10_POS                              RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC10_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC11 (rwh) */
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC11_POS                              RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_CMP_IRQ_NOTIFY_TBWC11_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC0_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC0_EN_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC0_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC1_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC1_EN_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC1_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC2_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC2_EN_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC2_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC3_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC3_EN_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC3_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC4_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC4_EN_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC4_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC5_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC5_EN_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC5_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC6_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC6_EN_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC6_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC7_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC7_EN_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC7_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC8_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC8_EN_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC8_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC9_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC9_EN_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC9_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC10_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC10_EN_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC10_EN_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_ABWC11_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC11_EN_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_IRQ_EN_ABWC11_EN_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC0_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC0_EN_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC0_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC1_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC1_EN_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC1_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC2_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC2_EN_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC2_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC3_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC3_EN_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC3_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC4_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC4_EN_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC4_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC5_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC5_EN_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC5_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC6_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC6_EN_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC6_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC7_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC7_EN_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC7_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC8_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC8_EN_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC8_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC9_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC9_EN_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC9_EN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC10_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC10_EN_IRQ_POS                           RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC10_EN_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_EN_TBWC11_EN_IRQ (rw) */
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC11_EN_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_CMP_IRQ_EN_TBWC11_EN_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC0 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC0_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC0_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC1 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC1_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC1_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC2 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC2_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC2_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC3 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC3_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC3_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC4 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC4_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC4_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC5 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC5_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC5_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC6 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC6_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC6_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC7 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC7_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC7_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC8 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC8_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC8_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC9 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC9_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC9_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC10 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC10_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC10_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC11 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC11_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_ABWC11_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC0 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC0_POS                          RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC0_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC1 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC1_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC1_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC2 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC2_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC2_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC3 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC3_POS                          RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC3_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC4 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC4_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC4_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC5 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC5_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC5_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC6 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC6_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC6_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC7 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC7_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC7_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC8 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC8_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC8_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC9 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC9_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC9_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC10 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC10_POS                         RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC10_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC11 (w) */
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC11_POS                         RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_CMP_IRQ_FORCINT_TRG_TBWC11_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMP_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_CMP_IRQ_MODE_IRQ_MODE_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMP_IRQ_MODE_IRQ_MODE_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ARU_ACCESS_ADDR (rw) */
#define RBA_REG_GTM_ARU_ACCESS_ADDR_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_ACCESS_ADDR_LEN                                    RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ARU_ACCESS_RREQ (rwh) */
#define RBA_REG_GTM_ARU_ACCESS_RREQ_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ARU_ACCESS_RREQ_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_ACCESS_WREQ (rwh) */
#define RBA_REG_GTM_ARU_ACCESS_WREQ_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ARU_ACCESS_WREQ_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_DATA_H_DATA (rw) */
#define RBA_REG_GTM_ARU_DATA_H_DATA_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DATA_H_DATA_LEN                                    RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DATA_L_DATA (rw) */
#define RBA_REG_GTM_ARU_DATA_L_DATA_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DATA_L_DATA_LEN                                    RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_ACCESS0_ADDR (rw) */
#define RBA_REG_GTM_ARU_DBG_ACCESS0_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_ACCESS0_ADDR_LEN                               RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ARU_DBG_DATA0_H_DATA (r) */
#define RBA_REG_GTM_ARU_DBG_DATA0_H_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA0_H_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_DATA0_L_DATA (r) */
#define RBA_REG_GTM_ARU_DBG_DATA0_L_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA0_L_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR (rw) */
#define RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_ACCESS1_ADDR_LEN                               RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ARU_DBG_DATA1_H_DATA (r) */
#define RBA_REG_GTM_ARU_DBG_DATA1_H_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA1_H_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_DBG_DATA1_L_DATA (r) */
#define RBA_REG_GTM_ARU_DBG_DATA1_L_DATA_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_DBG_DATA1_L_DATA_LEN                               RBA_REG_GTM_UL(29)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0 (rwh) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1 (rwh) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA1_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_NOTIFY_ACC_ACK (rwh) */
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_ACC_ACK_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ARU_IRQ_NOTIFY_ACC_ACK_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA0_IRQ_EN (rw) */
#define RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA0_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA0_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA1_IRQ_EN (rw) */
#define RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA1_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_IRQ_EN_NEW_DATA1_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_EN_ACC_ACK_IRQ_EN (rw) */
#define RBA_REG_GTM_ARU_IRQ_EN_ACC_ACK_IRQ_EN_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ARU_IRQ_EN_ACC_ACK_IRQ_EN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA0 (w) */
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA0_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA0_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA (w) */
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_NEW_DATA_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_ACC_ACK (w) */
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_ACC_ACK_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ARU_IRQ_FORCINT_TRG_ACC_ACK_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ARU_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_ARU_IRQ_MODE_IRQ_MODE_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ARU_IRQ_MODE_IRQ_MODE_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK0 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK0_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK1 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK1_POS                                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK1_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK2 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK2_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK2_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK3 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK3_POS                                 RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK3_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK4 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK4_POS                                 RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK4_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK5 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK5_POS                                 RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK5_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK6 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK6_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK6_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_CLK7 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK7_POS                                 RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_CMU_CLK_EN_EN_CLK7_LEN                                 RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_ECLK0 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK0_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK0_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_ECLK1 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK1_POS                                RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK1_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_ECLK2 (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK2_POS                                RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CMU_CLK_EN_EN_ECLK2_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_CLK_EN_EN_FXCLK (rw) */
#define RBA_REG_GTM_CMU_CLK_EN_EN_FXCLK_POS                                RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_CMU_CLK_EN_EN_FXCLK_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_CMU_GCLK_NUM_GCLK_NUM (rw) */
#define RBA_REG_GTM_CMU_GCLK_NUM_GCLK_NUM_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_GCLK_NUM_GCLK_NUM_LEN                              RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_GCLK_DEN_GCLK_DEN (rw) */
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

/* RBA_REG_GTM_CMU_CLK_5_CTRL_FXCLK_SEL (rw) */
#define RBA_REG_GTM_CMU_CLK_5_CTRL_FXCLK_SEL_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_CMU_CLK_5_CTRL_FXCLK_SEL_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMU_CLK_6_CTRL_CLK_CNT (rw) */
#define RBA_REG_GTM_CMU_CLK_6_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_6_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_6_CTRL_CLK6_SEL (rw) */
#define RBA_REG_GTM_CMU_CLK_6_CTRL_CLK6_SEL_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_CMU_CLK_6_CTRL_CLK6_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_CMU_CLK_7_CTRL_CLK_CNT (rw) */
#define RBA_REG_GTM_CMU_CLK_7_CTRL_CLK_CNT_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CMU_CLK_7_CTRL_CLK_CNT_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_CMU_CLK_7_CTRL_CLK7_SEL (rw) */
#define RBA_REG_GTM_CMU_CLK_7_CTRL_CLK7_SEL_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_CMU_CLK_7_CTRL_CLK7_SEL_LEN                            RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_BRC_SRCx_ADDR_ADDR (rw) */
#define RBA_REG_GTM_BRC_SRCx_ADDR_ADDR_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_SRCx_ADDR_ADDR_LEN                                 RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_BRC_SRCx_ADDR_BRC_MODE (rw) */
#define RBA_REG_GTM_BRC_SRCx_ADDR_BRC_MODE_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_SRCx_ADDR_BRC_MODE_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST0 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST0_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST1 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST1_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST1_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST2 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST2_POS                             RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST2_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST3 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST3_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST3_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST4 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST4_POS                             RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST4_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST5 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST5_POS                             RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST5_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST6 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST6_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST6_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST7 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST7_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST7_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST8 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST8_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST8_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST9 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST9_POS                             RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST9_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST10 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST10_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST10_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST11 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST11_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST11_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST12 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST12_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST12_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST13 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST13_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST13_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST14 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST14_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST14_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST15 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST15_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST15_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST16 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST16_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST16_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST17 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST17_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST17_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST18 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST18_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST18_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST19 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST19_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST19_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST20 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST20_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST20_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST21 (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST21_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_DEST21_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_SRCx_DEST_EN_TRASHBIN (rw) */
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_TRASHBIN_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_BRC_SRCx_DEST_EN_TRASHBIN_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR (rwh) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DEST_ERR_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDX (rwh) */
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDX_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_NOTIFY_DIDX_LEN                                RBA_REG_GTM_UL(12)

/* RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_EN (rw) */
#define RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_EN_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_EN_DEST_ERR_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_EN_DID_ENX (rw) */
#define RBA_REG_GTM_BRC_IRQ_EN_DID_ENX_POS                                 RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_EN_DID_ENX_LEN                                 RBA_REG_GTM_UL(12)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DEST_ERR (w) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DEST_ERR_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DEST_ERR_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DIDX (w) */
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DIDX_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_BRC_IRQ_FORCINT_TRG_DIDX_LEN                           RBA_REG_GTM_UL(12)

/* RBA_REG_GTM_BRC_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_BRC_IRQ_MODE_IRQ_MODE_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_IRQ_MODE_IRQ_MODE_LEN                              RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_BRC_RST_RST (w) */
#define RBA_REG_GTM_BRC_RST_RST_POS                                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_BRC_RST_RST_LEN                                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA0_IRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_NEW_DATA1_IRQ_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_0_ARU_ACC_ACK_IRQ_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ_POS                                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_0_BRC_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_0_AEI_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ_POS                                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_0_CMP_IRQ_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_0_SPE0_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_0_SPE1_IRQ_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_0_PSM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_DCG_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EDI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIN_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAX_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SIS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MSI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_MTI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SAS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W2I_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_W1I_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GLI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LLI_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ_POS                             RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_EI_IRQ_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_GL2I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_LL2I_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TE4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIT_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_CDIS_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_TORI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_1_DPLL_SORI_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_2_TIM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_2_TIM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_2_TIM2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_2_TIM3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_4_MCS0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ_POS                            RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ_POS                            RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ_POS                            RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_4_MCS1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_4_MCS2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ_POS                            RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ_POS                            RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ_POS                            RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ_POS                            RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ_POS                            RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ_POS                            RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_4_MCS3_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_6_TOM0_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ_POS                            RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_6_TOM1_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH0_IRQ_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH0_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH1_IRQ_POS                            RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH1_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH2_IRQ_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH2_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH3_IRQ_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH3_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH4_IRQ_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH4_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH5_IRQ_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH5_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH6_IRQ_POS                            RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH6_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH7_IRQ_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH7_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH8_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH8_IRQ_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH8_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH9_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH9_IRQ_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH9_IRQ_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH10_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH10_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH10_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH11_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH11_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH11_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH12_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH12_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH12_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH13_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH13_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH13_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH14_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH14_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH14_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_7_TOM2_CH15_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH15_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_7_TOM2_CH15_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ_POS                           RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ_POS                           RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ_POS                           RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM0_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ_POS                           RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ_POS                           RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ_POS                           RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ_POS                           RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM1_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ_POS                           RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ_POS                           RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ_POS                           RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ_POS                           RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ_POS                           RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM2_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH0_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH1_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ_POS                           RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH2_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ_POS                           RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH3_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ_POS                           RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH4_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ_POS                           RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH5_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ_POS                           RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH6_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ_POS                           RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_ICM_IRQG_9_ATOM3_CH7_IRQ_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH0_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH0_IRQ_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH0_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH1_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH1_IRQ_POS                          RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH1_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH2_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH2_IRQ_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH2_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH3_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH3_IRQ_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH3_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH4_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH4_IRQ_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH4_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH5_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH5_IRQ_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH5_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH6_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH6_IRQ_POS                          RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH6_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH7_IRQ (rh) */
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH7_IRQ_POS                          RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_ICM_IRQG_10_ATOM4_CH7_IRQ_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SPE_EN (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SPE_EN_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SPE_EN_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SIE0 (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SIE1 (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SIE2 (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SIE2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_TRIG_SEL (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_TRIG_SEL_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE0_CTRL_STAT_TRIG_SEL_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE0_CTRL_STAT_TIM_SEL (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_TIM_SEL_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_SPE0_CTRL_STAT_TIM_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_FSOM (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_FSOM_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_SPE0_CTRL_STAT_FSOM_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_SPE_PAT_PTR (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_SPE_PAT_PTR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE0_CTRL_STAT_SPE_PAT_PTR_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_CTRL_STAT_AIP (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_AIP_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE0_CTRL_STAT_AIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_CTRL_STAT_ADIR (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_ADIR_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_SPE0_CTRL_STAT_ADIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_PIP (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_PIP_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE0_CTRL_STAT_PIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_CTRL_STAT_PDIR (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_PDIR_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_SPE0_CTRL_STAT_PDIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_CTRL_STAT_NIP (r) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_NIP_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE0_CTRL_STAT_NIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_CTRL_STAT_FSOL (rw) */
#define RBA_REG_GTM_SPE0_CTRL_STAT_FSOL_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE0_CTRL_STAT_FSOL_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SPE0_PAT_IP0_VAL (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP0_VAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_PAT_IP0_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP0_PAT (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP0_PAT_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_PAT_IP0_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP1_VAL (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP1_VAL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE0_PAT_IP1_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP1_PAT (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP1_PAT_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_SPE0_PAT_IP1_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP2_VAL (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP2_VAL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE0_PAT_IP2_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP2_PAT (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP2_PAT_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_SPE0_PAT_IP2_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP3_VAL (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP3_VAL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE0_PAT_IP3_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP3_PAT (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP3_PAT_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_SPE0_PAT_IP3_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP4_VAL (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP4_VAL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE0_PAT_IP4_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP4_PAT (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP4_PAT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_SPE0_PAT_IP4_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP5_VAL (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP5_VAL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE0_PAT_IP5_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP5_PAT (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP5_PAT_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_SPE0_PAT_IP5_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP6_VAL (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP6_VAL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE0_PAT_IP6_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP6_PAT (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP6_PAT_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_SPE0_PAT_IP6_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_PAT_IP7_VAL (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP7_VAL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_SPE0_PAT_IP7_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_PAT_IP7_PAT (rw) */
#define RBA_REG_GTM_SPE0_PAT_IP7_PAT_POS                                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_SPE0_PAT_IP7_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE0_OUT_PATx_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE0_OUT_PATx_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_OUT_PATx_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE0_OUT_CTRL_SPE_OUT_CTRL (rw) */
#define RBA_REG_GTM_SPE0_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD (rwh) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG (rwh) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR (rwh) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS (rwh) */
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_EN_SPE_NIPD_IRQ_EN (rw) */
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_NIPD_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_NIPD_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_EN_SPE_DCHG_IRQ_EN (rw) */
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_DCHG_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_DCHG_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_EN_SPE_PERR_IRQ_EN (rw) */
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_PERR_IRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_PERR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_EN_SPE_BIS_IRQ_EN (rw) */
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_BIS_IRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_IRQ_EN_SPE_BIS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_NIPD (w) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_DCHG (w) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_PERR (w) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_BIS (w) */
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE0_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE0_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_SPE0_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE0_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE1_CTRL_STAT_SPE_EN (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SPE_EN_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SPE_EN_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_SIE0 (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE0_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE0_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_SIE1 (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE1_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE1_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_SIE2 (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE2_POS                                RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SIE2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_TRIG_SEL (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_TRIG_SEL_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE1_CTRL_STAT_TRIG_SEL_LEN                            RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_SPE1_CTRL_STAT_TIM_SEL (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_TIM_SEL_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_SPE1_CTRL_STAT_TIM_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_FSOM (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_FSOM_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_SPE1_CTRL_STAT_FSOM_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_SPE_PAT_PTR (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_SPE_PAT_PTR_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE1_CTRL_STAT_SPE_PAT_PTR_LEN                         RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_CTRL_STAT_AIP (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_AIP_POS                                 RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE1_CTRL_STAT_AIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_CTRL_STAT_ADIR (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_ADIR_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_SPE1_CTRL_STAT_ADIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_PIP (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_PIP_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE1_CTRL_STAT_PIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_CTRL_STAT_PDIR (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_PDIR_POS                                RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_SPE1_CTRL_STAT_PDIR_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_CTRL_STAT_NIP (r) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_NIP_POS                                 RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE1_CTRL_STAT_NIP_LEN                                 RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_CTRL_STAT_FSOL (rw) */
#define RBA_REG_GTM_SPE1_CTRL_STAT_FSOL_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE1_CTRL_STAT_FSOL_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_SPE1_PAT_IP0_VAL (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP0_VAL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_PAT_IP0_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP0_PAT (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP0_PAT_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_PAT_IP0_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP1_VAL (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP1_VAL_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_SPE1_PAT_IP1_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP1_PAT (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP1_PAT_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_SPE1_PAT_IP1_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP2_VAL (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP2_VAL_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_SPE1_PAT_IP2_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP2_PAT (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP2_PAT_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_SPE1_PAT_IP2_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP3_VAL (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP3_VAL_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_SPE1_PAT_IP3_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP3_PAT (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP3_PAT_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_SPE1_PAT_IP3_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP4_VAL (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP4_VAL_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_SPE1_PAT_IP4_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP4_PAT (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP4_PAT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_SPE1_PAT_IP4_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP5_VAL (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP5_VAL_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_SPE1_PAT_IP5_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP5_PAT (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP5_PAT_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_SPE1_PAT_IP5_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP6_VAL (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP6_VAL_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_SPE1_PAT_IP6_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP6_PAT (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP6_PAT_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_SPE1_PAT_IP6_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_PAT_IP7_VAL (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP7_VAL_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_SPE1_PAT_IP7_VAL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_PAT_IP7_PAT (rw) */
#define RBA_REG_GTM_SPE1_PAT_IP7_PAT_POS                                   RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_SPE1_PAT_IP7_PAT_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_SPE1_OUT_PATx_SPE_OUT_PAT (rw) */
#define RBA_REG_GTM_SPE1_OUT_PATx_SPE_OUT_PAT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_PATx_SPE_OUT_PAT_LEN                          RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_OUT_CTRL_SPE_OUT_CTRL (rw) */
#define RBA_REG_GTM_SPE1_OUT_CTRL_SPE_OUT_CTRL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_OUT_CTRL_SPE_OUT_CTRL_LEN                         RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD (rwh) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_NIPD_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG (rwh) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_DCHG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR (rwh) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR_POS                           RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_PERR_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS (rwh) */
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_IRQ_NOTIFY_SPE_BIS_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_EN_SPE_NIPD_IRQ_EN (rw) */
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_NIPD_IRQ_EN_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_NIPD_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_EN_SPE_DCHG_IRQ_EN (rw) */
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_DCHG_IRQ_EN_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_DCHG_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_EN_SPE_PERR_IRQ_EN (rw) */
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_PERR_IRQ_EN_POS                        RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_PERR_IRQ_EN_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_EN_SPE_BIS_IRQ_EN (rw) */
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_BIS_IRQ_EN_POS                         RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_IRQ_EN_SPE_BIS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_NIPD (w) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_NIPD_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_NIPD_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_DCHG (w) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_DCHG_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_DCHG_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_PERR (w) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_PERR_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_PERR_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_BIS (w) */
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_BIS_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_SPE1_IRQ_FORCINT_TRG_SPE_BIS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_SPE1_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_SPE1_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_SPE1_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN (rwh) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CTRL_TIM_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_CTRL_TIM_MODE_LEN                             RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHy_CTRL_OSM (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_OSM_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_CTRL_OSM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_ARU_EN (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_ARU_EN_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_CTRL_ARU_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_CICTRL (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_CICTRL_POS                               RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_CHy_CTRL_CICTRL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL_POS                            RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIMx_CHy_CTRL_TBU0X_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_POS                             RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHy_CTRL_GPR0_SEL_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_CTRL_GPR1_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_GPR1_SEL_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TIMx_CHy_CTRL_GPR1_SEL_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_CTRL_CNTS_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_CNTS_SEL_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TIMx_CHy_CTRL_CNTS_SEL_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_DSL (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_DSL_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_TIMx_CHy_CTRL_DSL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_ISL (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_ISL_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TIMx_CHy_CTRL_ISL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_EN (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_EN_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_EN_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CNT_FRQ (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CNT_FRQ_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CNT_FRQ_LEN                          RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_RE (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_RE_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_RE_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_RE (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_RE_POS                           RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_RE_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_FE (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_FE_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_MODE_FE_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_FE (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_FE_POS                           RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_TIMx_CHy_CTRL_FLT_CTR_FE_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_CTRL_CLK_SEL (rw) */
#define RBA_REG_GTM_TIMx_CHy_CTRL_CLK_SEL_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_CTRL_CLK_SEL_LEN                              RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHy_FLT_RE_FLT_RE (rw) */
#define RBA_REG_GTM_TIMx_CHy_FLT_RE_FLT_RE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_FLT_RE_FLT_RE_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_FLT_FE_FLT_FE (rw) */
#define RBA_REG_GTM_TIMx_CHy_FLT_FE_FLT_FE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_FLT_FE_FLT_FE_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_TDU_TO_EN (rw) */
#define RBA_REG_GTM_TIMx_CHy_TDU_TO_EN_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_TDU_TO_EN_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_TDU_TCS (rw) */
#define RBA_REG_GTM_TIMx_CHy_TDU_TCS_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_TDU_TCS_LEN                                   RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TIMx_CHy_TDU_TOV (rw) */
#define RBA_REG_GTM_TIMx_CHy_TDU_TOV_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TIMx_CHy_TDU_TOV_LEN                                   RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_TDU_TO_CNT (r) */
#define RBA_REG_GTM_TIMx_CHy_TDU_TO_CNT_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TIMx_CHy_TDU_TO_CNT_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_GPR0_GPR0 (r) */
#define RBA_REG_GTM_TIMx_CHy_GPR0_GPR0_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_GPR0_GPR0_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_GPR0_ECNT (r) */
#define RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_GPR1_GPR1 (r) */
#define RBA_REG_GTM_TIMx_CHy_GPR1_GPR1_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_GPR1_GPR1_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_GPR1_ECNT (r) */
#define RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_CNT_CNT (r) */
#define RBA_REG_GTM_TIMx_CHy_CNT_CNT_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CNT_CNT_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_CNTS_CNTS (rw) */
#define RBA_REG_GTM_TIMx_CHy_CNTS_CNTS_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_CNTS_CNTS_LEN                                 RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TIMx_CHy_CNTS_ECNT (r) */
#define RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_POS                                 RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_LEN                                 RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL (rwh) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL (rwh) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_ECNTOFL_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL (rwh) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS                         RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPRZOFL (rwh) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPRZOFL_POS                        RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GPRZOFL_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET (rwh) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET (rwh) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_GLITCHDET_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_ECNTOFL_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_ECNTOFL_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_ECNTOFL_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_CNTOFL_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_CNTOFL_IRQ_EN_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_CNTOFL_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_GPRZOFL_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GPRZOFL_IRQ_EN_POS                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GPRZOFL_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN (rw) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN_POS                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_NEWVAL (w) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_NEWVAL_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_NEWVAL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_ECNTOFL (w) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_ECNTOFL_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_ECNTOFL_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_CNTOFL (w) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_CNTOFL_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_CNTOFL_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GPRZOFL (w) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GPRZOFL_POS                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GPRZOFL_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_TODET (w) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_TODET_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_TODET_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GLITCHDET (w) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GLITCHDET_POS                 RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_CHy_IRQ_FORCINT_TRG_GLITCHDET_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_CHy_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_TIMx_CHy_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_CHy_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TIMx_RST_RST_CH0 (w) */
#define RBA_REG_GTM_TIMx_RST_RST_CH0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TIMx_RST_RST_CH0_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH1 (w) */
#define RBA_REG_GTM_TIMx_RST_RST_CH1_POS                                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TIMx_RST_RST_CH1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH2 (w) */
#define RBA_REG_GTM_TIMx_RST_RST_CH2_POS                                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TIMx_RST_RST_CH2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH3 (w) */
#define RBA_REG_GTM_TIMx_RST_RST_CH3_POS                                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_TIMx_RST_RST_CH3_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH4 (w) */
#define RBA_REG_GTM_TIMx_RST_RST_CH4_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TIMx_RST_RST_CH4_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH5 (w) */
#define RBA_REG_GTM_TIMx_RST_RST_CH5_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_TIMx_RST_RST_CH5_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH6 (w) */
#define RBA_REG_GTM_TIMx_RST_RST_CH6_POS                                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TIMx_RST_RST_CH6_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TIMx_RST_RST_CH7 (w) */
#define RBA_REG_GTM_TIMx_RST_RST_CH7_POS                                   RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_TIMx_RST_RST_CH7_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG (w) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_HOST_TRIG_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH0 (w) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH0_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH0_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH1 (w) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH1_POS                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH1_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH2 (w) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH2_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH2_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH3 (w) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH3_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH3_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH4 (w) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH4_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH4_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH5 (w) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH5_POS                         RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH5_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH6 (w) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH6_POS                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH6_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH7 (w) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH7_POS                         RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_RST_CH7_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL0 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL0_POS                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL0_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL1 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL1_POS                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL1_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL2 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL2_POS                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL2_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL3 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL3_POS                      RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL3_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL4_POS                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL4_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL5_POS                      RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL5_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL6_POS                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL6_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL7 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL7_POS                      RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TOMx_TGCy_GLB_CTRL_UPEN_CTRL7_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL0 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL1 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL2 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL3 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL7 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_CTRL_ENDIS_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT0 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT1 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT2 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT3 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT4 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT5 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT6 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT7 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_ENDIS_STAT_ENDIS_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_ACT_TB_ACT_TB (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_ACT_TB_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_ACT_TB_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TOMx_TGCy_ACT_TB_TB_TRIG (rwh) */
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_TB_TRIG_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_TB_TRIG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_TGCy_ACT_TB_TBU_SEL (rw) */
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_TBU_SEL_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_TOMx_TGCy_ACT_TB_TBU_SEL_LEN                           RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL0 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL1 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL2 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL3 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL7 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_CTRL_OUTEN_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT0 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT1 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT2 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT3 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT4 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT5 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT6 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT7 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_OUTEN_STAT_OUTEN_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL0 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL0_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL1 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL1_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL2 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL2_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL3 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL3_POS                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL4 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL4_POS                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL5 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL5_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL6 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL6_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL7 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL7_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_FUPD_CTRL7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH0 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH0_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH1 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH1_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH2 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH2_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH3 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH3_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH4 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH4_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH5 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH5_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH6 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH6_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH7 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH7_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_TOMx_TGCy_FUPD_CTRL_RSTCN0_CH7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG0 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG0_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG0_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG1 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG1_POS                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG1_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG2 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG2_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG2_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG3 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG3_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG3_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG4 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG4_POS                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG4_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG5 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG5_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG5_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG6 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG6_POS                       RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG6_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG7 (rw) */
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG7_POS                       RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_TOMx_TGCy_INT_TRIG_INT_TRIG7_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_TOMx_CHy_CTRL_SL (rw) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_SL_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_TOMx_CHy_CTRL_SL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_CLK_SRC_SR (rw) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_CLK_SRC_SR_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_TOMx_CHy_CTRL_CLK_SRC_SR_LEN                           RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_TOMx_CHy_CTRL_RST_CCU0 (rw) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_RST_CCU0_POS                             RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_TOMx_CHy_CTRL_RST_CCU0_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_TRIGOUT (rw) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_TRIGOUT_POS                              RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_TOMx_CHy_CTRL_TRIGOUT_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_OSM (rw) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_OSM_POS                                  RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_TOMx_CHy_CTRL_OSM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_SPEM (rw) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_SPEM_POS                                 RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_TOMx_CHy_CTRL_SPEM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CTRL_GCM (rw) */
#define RBA_REG_GTM_TOMx_CHy_CTRL_GCM_POS                                  RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_TOMx_CHy_CTRL_GCM_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_CN0_CN0 (rw) */
#define RBA_REG_GTM_TOMx_CHy_CN0_CN0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_CN0_CN0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_CM0_CM0 (rw) */
#define RBA_REG_GTM_TOMx_CHy_CM0_CM0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_CM0_CM0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_SR0_SR0 (rw) */
#define RBA_REG_GTM_TOMx_CHy_SR0_SR0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_SR0_SR0_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_CM1_CM1 (rw) */
#define RBA_REG_GTM_TOMx_CHy_CM1_CM1_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_CM1_CM1_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_SR1_SR1 (rw) */
#define RBA_REG_GTM_TOMx_CHy_SR1_SR1_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_SR1_SR1_LEN                                   RBA_REG_GTM_UL(16)

/* RBA_REG_GTM_TOMx_CHy_STAT_OL (r) */
#define RBA_REG_GTM_TOMx_CHy_STAT_OL_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_STAT_OL_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC (rwh) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU0TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC (rwh) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC_POS                         RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHy_IRQ_NOTIFY_CCU1TC_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN (rw) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_POS                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN (rw) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_POS                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU0TC0 (w) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU0TC0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU0TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU1TC0 (w) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU1TC0_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_TOMx_CHy_IRQ_FORCINT_TRG_CCU1TC0_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_TOMx_CHy_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_TOMx_CHy_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TOMx_CHy_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_HOST_TRIG_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0 (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0_POS                         RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH0_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH1 (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH1_POS                         RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH1_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH2 (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH2_POS                         RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH2_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH3 (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH3_POS                         RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH3_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH4 (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH4_POS                         RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH4_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH5 (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH5_POS                         RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH5_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH6 (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH6_POS                         RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH6_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH7 (w) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH7_POS                         RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_RST_CH7_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL0_POS                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL0_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL1_POS                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL1_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL2_POS                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL2_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL3_POS                      RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL3_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL4_POS                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL4_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL5_POS                      RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL5_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL6_POS                      RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL6_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL7_POS                      RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ATOMx_AGC_GLB_CTRL_UPEN_CTRL7_LEN                      RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_CTRL_ENDIS_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_ENDIS_STAT_ENDIS_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_ACT_TB_ACT_TB (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_ACT_TB_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_ACT_TB_LEN                            RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_AGC_ACT_TB_TB_TRIG (rwh) */
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_TB_TRIG_POS                           RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_TB_TRIG_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_AGC_ACT_TB_TBU_SEL (rw) */
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_TBU_SEL_POS                           RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ATOMx_AGC_ACT_TB_TBU_SEL_LEN                           RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_CTRL_OUTEN_CTRL7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT0_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT0_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT1_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT1_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT2_POS                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT2_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT3_POS                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT3_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT4_POS                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT4_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT5_POS                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT5_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT6_POS                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT6_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT7_POS                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_OUTEN_STAT_OUTEN_STAT7_LEN                   RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL0_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL1_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL2_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL3_POS                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL4_POS                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL5_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL6_POS                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL7_POS                     RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_FUPD_CTRL7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH0_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH0_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH1_POS                     RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH1_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH2_POS                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH2_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH3_POS                     RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH3_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH4_POS                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH4_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH5_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH5_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH6_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH6_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH7_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_ATOMx_AGC_FUPD_CTRL_RSTCN0_CH7_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG0 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG0_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG0_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG1 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG1_POS                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG1_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG2 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG2_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG2_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG3 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG3_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG3_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG4 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG4_POS                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG4_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG5 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG5_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG5_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG6 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG6_POS                       RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG6_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG7 (rw) */
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG7_POS                       RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_ATOMx_AGC_INT_TRIG_INT_TRIG7_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_MODE (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_MODE_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_MODE_LEN                                RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_TB12_SEL (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TB12_SEL_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TB12_SEL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ARU_EN_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_ACB (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_POS                                 RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ACB_LEN                                 RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CMP_CTRL_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_SL (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_CLK_SRC_LEN                             RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ_POS                              RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_WR_REQ_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_RST_CCU0_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_TRIGOUT (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TRIGOUT_POS                             RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_TRIGOUT_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_SLA (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_POS                                 RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_SLA_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_OSM (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_POS                                 RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_OSM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_CTRL_ABM (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ABM_POS                                 RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_ATOMx_CHy_CTRL_ABM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_OL (r) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_OL_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_STAT_OL_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_ACBI (r) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBI_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBI_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_STAT_DV (r) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_DV_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_ATOMx_CHy_STAT_DV_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_WRF (rwh) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_WRF_POS                                 RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_ATOMx_CHy_STAT_WRF_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_STAT_ACBO (r) */
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_ATOMx_CHy_STAT_ACBO_LEN                                RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR0_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1_POS                           RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_ATOMx_CHy_RDADDR_RDADDR1_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_ATOMx_CHy_CN0_CN0 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CN0_CN0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_CN0_CN0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_CM0_CM0 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CM0_CM0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_CM0_CM0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_SR0_SR0 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_SR0_SR0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_SR0_SR0_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_CM1_CM1 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_CM1_CM1_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_CM1_CM1_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_SR1_SR1 (rw) */
#define RBA_REG_GTM_ATOMx_CHy_SR1_SR1_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_SR1_SR1_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC (rwh) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU0TC_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC (rwh) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC_POS                        RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_NOTIFY_CCU1TC_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN (rw) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN (rw) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU0TC (w) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU0TC_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU0TC_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU1TC (w) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU1TC_POS                   RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_FORCINT_TRG_CCU1TC_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_ATOMx_CHy_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_ATOMx_CHy_IRQ_MODE_IRQ_MODE_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ATOMx_CHy_IRQ_MODE_IRQ_MODE_LEN                        RBA_REG_GTM_UL(2)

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

/* RBA_REG_GTM_FIFOx_CHy_CTRL_RBM (rw) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RBM_POS                                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RBM_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_RAP (rw) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RAP_POS                                 RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_RAP_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_FLUSH (w) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_FLUSH_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_FLUSH_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_CTRL_WULOCK (rw) */
#define RBA_REG_GTM_FIFOx_CHy_CTRL_WULOCK_POS                              RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_CTRL_WULOCK_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_END_ADDR_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHy_END_ADDR_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_END_ADDR_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_START_ADDR_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHy_START_ADDR_ADDR_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_START_ADDR_ADDR_LEN                          RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_UPPER_WM_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHy_UPPER_WM_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_UPPER_WM_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_LOWER_WM_ADDR (rw) */
#define RBA_REG_GTM_FIFOx_CHy_LOWER_WM_ADDR_POS                            RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_LOWER_WM_ADDR_LEN                            RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY (r) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_EMPTY_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_FULL (r) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_FULL_POS                              RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_FULL_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM (r) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_LOW_WM_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM (r) */
#define RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM_POS                             RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_STATUS_UP_WM_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL (r) */
#define RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_FILL_LEVEL_LEVEL_LEN                         RBA_REG_GTM_UL(11)

/* RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR (r) */
#define RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_WR_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR (r) */
#define RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR_POS                              RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_RD_PTR_ADDR_LEN                              RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY (rwh) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY_POS                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_EMPTY_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL (rwh) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_FULL_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM (rwh) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM_POS                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_LWM_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_UWM (rwh) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_UWM_POS                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_NOTIFY_FIFO_UWM_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_EMPTY_IRQ_EN (rw) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_EMPTY_IRQ_EN_POS                 RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_EMPTY_IRQ_EN_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_FULL_IRQ_EN (rw) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_FULL_IRQ_EN_POS                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_FULL_IRQ_EN_LEN                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_LWM_IRQ_EN (rw) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_LWM_IRQ_EN_POS                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_LWM_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_UWM_IRQ_EN (rw) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_UWM_IRQ_EN_POS                   RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_EN_FIFO_UWM_IRQ_EN_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_EMPTY (w) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_EMPTY_POS               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_EMPTY_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_FULL (w) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_FULL_POS                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_FULL_LEN                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_LWM (w) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_LWM_POS                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_LWM_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_UWM (w) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_UWM_POS                 RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_FORCINT_TRG_FIFO_UWM_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_IRQ_MODE_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_IRQ_MODE_LEN                        RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYSTERESIS (rw) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYSTERESIS_POS                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYSTERESIS_LEN                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYST_DIR (rw) */
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYST_DIR_POS                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_FIFOx_CHy_IRQ_MODE_DMA_HYST_DIR_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_MLT (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_MLT_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_0_MLT_LEN                                    RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_CTRL_0_IFP (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_IFP_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_IFP_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SNU (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_SNU_POS                                    RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_0_SNU_LEN                                    RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_0_TNU (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_TNU_POS                                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_0_TNU_LEN                                    RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_CTRL_0_AMS (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_AMS_POS                                    RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_0_AMS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_AMT (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_AMT_POS                                    RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_0_AMT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_IDS (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_IDS_POS                                    RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_0_IDS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_IDT (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_IDT_POS                                    RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_0_IDT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SEN (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_SEN_POS                                    RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_CTRL_0_SEN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_TEN (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_TEN_POS                                    RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_CTRL_0_TEN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_RMO (rw) */
#define RBA_REG_GTM_DPLL_CTRL_0_RMO_POS                                    RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_RMO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_DMO (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_DMO_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_1_DMO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_DEN (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_DEN_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_CTRL_1_DEN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_COA (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_COA_POS                                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CTRL_1_COA_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_PIT (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_PIT_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_CTRL_1_PIT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SGE1 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_SGE1_POS                                   RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CTRL_1_SGE1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_DLM1 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_DLM1_POS                                   RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CTRL_1_DLM1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_PCM1 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_PCM1_POS                                   RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CTRL_1_PCM1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SGE2 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_SGE2_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_1_SGE2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_DLM2 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_DLM2_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_1_DLM2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_PCM2 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_PCM2_POS                                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_1_PCM2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SYN_NS (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_SYN_NS_POS                                 RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_1_SYN_NS_LEN                                 RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_1_SYN_NT (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_SYN_NT_POS                                 RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_1_SYN_NT_LEN                                 RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_1_SWR (w) */
#define RBA_REG_GTM_DPLL_CTRL_1_SWR_POS                                    RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_1_SWR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SYSF (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_SYSF_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_CTRL_1_SYSF_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_TS0_HRS (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_TS0_HRS_POS                                RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_1_TS0_HRS_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_TS0_HRT (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_TS0_HRT_POS                                RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_1_TS0_HRT_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SMC (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_SMC_POS                                    RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_1_SMC_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SSL (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_SSL_POS                                    RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_1_SSL_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_CTRL_1_TSL (rw) */
#define RBA_REG_GTM_DPLL_CTRL_1_TSL_POS                                    RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_CTRL_1_TSL_LEN                                    RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN0 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN0_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN0_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN1 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN1_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN2 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN2_POS                                   RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN3 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN3_POS                                   RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN3_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN4 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN4_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN4_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN5 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN5_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN5_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN6 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN6_POS                                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN6_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_AEN7 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_2_AEN7_POS                                   RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_CTRL_2_AEN7_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD0 (w) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD0_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD0_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD1 (w) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD1_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD2 (w) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD2_POS                                   RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD3 (w) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD3_POS                                   RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD3_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD4 (w) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD4_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD4_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD5 (w) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD5_POS                                   RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD5_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD6 (w) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD6_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD6_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_2_WAD7 (w) */
#define RBA_REG_GTM_DPLL_CTRL_2_WAD7_POS                                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_2_WAD7_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN8 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN8_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN8_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN9 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN9_POS                                   RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN9_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN10 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN10_POS                                  RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN10_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN11 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN11_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN11_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN12 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN12_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN12_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN13 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN13_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN13_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN14 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN14_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN14_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_AEN15 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_3_AEN15_POS                                  RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_CTRL_3_AEN15_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD8 (w) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD8_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD8_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD9 (w) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD9_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD9_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD10 (w) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD10_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD10_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD11 (w) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD11_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD11_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD12 (w) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD12_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD12_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD13 (w) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD13_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD13_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD14 (w) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD14_POS                                  RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD14_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_3_WAD15 (w) */
#define RBA_REG_GTM_DPLL_CTRL_3_WAD15_POS                                  RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_3_WAD15_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN16 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN16_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN16_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN17 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN17_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN17_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN18 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN18_POS                                  RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN18_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN19 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN19_POS                                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN19_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN20 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN20_POS                                  RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN20_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN21 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN21_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN21_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN22 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN22_POS                                  RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN22_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_AEN23 (rw) */
#define RBA_REG_GTM_DPLL_CTRL_4_AEN23_POS                                  RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_CTRL_4_AEN23_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD16 (w) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD16_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD16_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD17 (w) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD17_POS                                  RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD17_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD18 (w) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD18_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD18_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD19 (w) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD19_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD19_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD20 (w) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD20_POS                                  RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD20_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD21 (w) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD21_POS                                  RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD21_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD22 (w) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD22_POS                                  RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD22_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_4_WAD23 (w) */
#define RBA_REG_GTM_DPLL_CTRL_4_WAD23_POS                                  RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_4_WAD23_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSON (rwh) */
#define RBA_REG_GTM_DPLL_STATUS_CSON_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_STATUS_CSON_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSO (rwh) */
#define RBA_REG_GTM_DPLL_STATUS_CSO_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_STATUS_CSO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CTON (rwh) */
#define RBA_REG_GTM_DPLL_STATUS_CTON_POS                                   RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_STATUS_CTON_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CTO (rwh) */
#define RBA_REG_GTM_DPLL_STATUS_CTO_POS                                    RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_STATUS_CTO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CRO (w) */
#define RBA_REG_GTM_DPLL_STATUS_CRO_POS                                    RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_STATUS_CRO_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RCS (r) */
#define RBA_REG_GTM_DPLL_STATUS_RCS_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_STATUS_RCS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RCT (r) */
#define RBA_REG_GTM_DPLL_STATUS_RCT_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_STATUS_RCT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_PSE (r) */
#define RBA_REG_GTM_DPLL_STATUS_PSE_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_STATUS_PSE_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SOR (rwh) */
#define RBA_REG_GTM_DPLL_STATUS_SOR_POS                                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_STATUS_SOR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_MS (rwh) */
#define RBA_REG_GTM_DPLL_STATUS_MS_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_STATUS_MS_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_TOR (rwh) */
#define RBA_REG_GTM_DPLL_STATUS_TOR_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_STATUS_TOR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_MT (rwh) */
#define RBA_REG_GTM_DPLL_STATUS_MT_POS                                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_STATUS_MT_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_RAM2_ERR (rwh) */
#define RBA_REG_GTM_DPLL_STATUS_RAM2_ERR_POS                               RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_STATUS_RAM2_ERR_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOW_RES (r) */
#define RBA_REG_GTM_DPLL_STATUS_LOW_RES_POS                                RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_STATUS_LOW_RES_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSVS (r) */
#define RBA_REG_GTM_DPLL_STATUS_CSVS_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_STATUS_CSVS_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CSVT (r) */
#define RBA_REG_GTM_DPLL_STATUS_CSVT_POS                                   RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_STATUS_CSVT_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CAIP2 (r) */
#define RBA_REG_GTM_DPLL_STATUS_CAIP2_POS                                  RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_STATUS_CAIP2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_CAIP1 (r) */
#define RBA_REG_GTM_DPLL_STATUS_CAIP1_POS                                  RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_STATUS_CAIP1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ISN (r) */
#define RBA_REG_GTM_DPLL_STATUS_ISN_POS                                    RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_STATUS_ISN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ITN (r) */
#define RBA_REG_GTM_DPLL_STATUS_ITN_POS                                    RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_STATUS_ITN_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_BWD2 (r) */
#define RBA_REG_GTM_DPLL_STATUS_BWD2_POS                                   RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_STATUS_BWD2_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_BWD1 (r) */
#define RBA_REG_GTM_DPLL_STATUS_BWD1_POS                                   RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_STATUS_BWD1_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOCK2 (r) */
#define RBA_REG_GTM_DPLL_STATUS_LOCK2_POS                                  RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_STATUS_LOCK2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SYS (r) */
#define RBA_REG_GTM_DPLL_STATUS_SYS_POS                                    RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_STATUS_SYS_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_SYT (r) */
#define RBA_REG_GTM_DPLL_STATUS_SYT_POS                                    RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_STATUS_SYT_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_FSD (r) */
#define RBA_REG_GTM_DPLL_STATUS_FSD_POS                                    RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_STATUS_FSD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_FTD (r) */
#define RBA_REG_GTM_DPLL_STATUS_FTD_POS                                    RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_STATUS_FTD_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_LOCK1 (r) */
#define RBA_REG_GTM_DPLL_STATUS_LOCK1_POS                                  RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_STATUS_LOCK1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_STATUS_ERR (r) */
#define RBA_REG_GTM_DPLL_STATUS_ERR_POS                                    RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_STATUS_ERR_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_ACT_STA_ACT_NI (rw) */
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_NI_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACT_STA_ACT_NI_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_OSW_SWON_S (r) */
#define RBA_REG_GTM_DPLL_OSW_SWON_S_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_OSW_SWON_S_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_OSW_SWON_T (r) */
#define RBA_REG_GTM_DPLL_OSW_SWON_T_POS                                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_OSW_SWON_T_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_OSW_OSS (rw) */
#define RBA_REG_GTM_DPLL_OSW_OSS_POS                                       RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_OSW_OSS_LEN                                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A (r) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2A_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B (r) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C (r) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2C_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D (r) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D_POS                                RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2D_LEN                                RBA_REG_GTM_UL(8)

/* RBA_REG_GTM_DPLL_APT_WAPT (w) */
#define RBA_REG_GTM_DPLL_APT_WAPT_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_APT_WAPT_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_APT (rw) */
#define RBA_REG_GTM_DPLL_APT_APT_POS                                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APT_APT_LEN                                       RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APT_WAPT_2B (w) */
#define RBA_REG_GTM_DPLL_APT_WAPT_2B_POS                                   RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_APT_WAPT_2B_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_APT_2B (rw) */
#define RBA_REG_GTM_DPLL_APT_APT_2B_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APT_APT_2B_LEN                                    RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APS_WAPS (w) */
#define RBA_REG_GTM_DPLL_APS_WAPS_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_APS_WAPS_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APS_APS (rw) */
#define RBA_REG_GTM_DPLL_APS_APS_POS                                       RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APS_APS_LEN                                       RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APS_WAPS_1C2 (w) */
#define RBA_REG_GTM_DPLL_APS_WAPS_1C2_POS                                  RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_APS_WAPS_1C2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APS_APS_1C2 (rw) */
#define RBA_REG_GTM_DPLL_APS_APS_1C2_POS                                   RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APS_APS_1C2_LEN                                   RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APT_2c_APT_2C (rw) */
#define RBA_REG_GTM_DPLL_APT_2c_APT_2C_POS                                 RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APT_2c_APT_2C_LEN                                 RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APS_1c3_APS_1C3 (rw) */
#define RBA_REG_GTM_DPLL_APS_1c3_APS_1C3_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_APS_1c3_APS_1C3_LEN                               RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUTC_NUTE (rw) */
#define RBA_REG_GTM_DPLL_NUTC_NUTE_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NUTC_NUTE_LEN                                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_NUTC_FST (rw) */
#define RBA_REG_GTM_DPLL_NUTC_FST_POS                                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_NUTC_FST_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUTC_SYN_T (rw) */
#define RBA_REG_GTM_DPLL_NUTC_SYN_T_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_NUTC_SYN_T_LEN                                    RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DPLL_NUTC_SYN_T_OLD (rw) */
#define RBA_REG_GTM_DPLL_NUTC_SYN_T_OLD_POS                                RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_NUTC_SYN_T_OLD_LEN                                RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_DPLL_NUTC_VTN (rw) */
#define RBA_REG_GTM_DPLL_NUTC_VTN_POS                                      RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_NUTC_VTN_LEN                                      RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUTC_WNUT (w) */
#define RBA_REG_GTM_DPLL_NUTC_WNUT_POS                                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_NUTC_WNUT_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUTC_WSYN (w) */
#define RBA_REG_GTM_DPLL_NUTC_WSYN_POS                                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_NUTC_WSYN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUTC_WVTN (w) */
#define RBA_REG_GTM_DPLL_NUTC_WVTN_POS                                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_NUTC_WVTN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_NUSE (rw) */
#define RBA_REG_GTM_DPLL_NUSC_NUSE_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NUSC_NUSE_LEN                                     RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUSC_FSS (rw) */
#define RBA_REG_GTM_DPLL_NUSC_FSS_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_NUSC_FSS_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_SYN_S (rw) */
#define RBA_REG_GTM_DPLL_NUSC_SYN_S_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_NUSC_SYN_S_LEN                                    RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUSC_SYN_S_OLD (rw) */
#define RBA_REG_GTM_DPLL_NUSC_SYN_S_OLD_POS                                RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_NUSC_SYN_S_OLD_LEN                                RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUSC_VSN (rw) */
#define RBA_REG_GTM_DPLL_NUSC_VSN_POS                                      RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_NUSC_VSN_LEN                                      RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_NUSC_WNUS (w) */
#define RBA_REG_GTM_DPLL_NUSC_WNUS_POS                                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_NUSC_WNUS_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_WSYN (w) */
#define RBA_REG_GTM_DPLL_NUSC_WSYN_POS                                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_NUSC_WSYN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NUSC_WVSN (w) */
#define RBA_REG_GTM_DPLL_NUSC_WVSN_POS                                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_NUSC_WVSN_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_NTI_CNT_NTI_CNT (rw) */
#define RBA_REG_GTM_DPLL_NTI_CNT_NTI_CNT_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_NTI_CNT_NTI_CNT_LEN                               RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PDI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI_POS                                RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PEI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI_POS                               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TINI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI_POS                               RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TAXI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI_POS                               RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SISI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI_POS                               RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TISI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI_POS                                RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MSI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI_POS                                RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_MTI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI_POS                               RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SASI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI_POS                               RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TASI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI_POS                                RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_PWI_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I_POS                                RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W2I_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I_POS                                RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_W1I_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I_POS                               RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I_POS                               RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI_POS                                 RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_EI_LEN                                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_GL2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I_POS                               RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_LL2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I_POS                               RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE0I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I_POS                               RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE1I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I_POS                               RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE2I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I_POS                               RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE3I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I_POS                               RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TE4I_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI_POS                               RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDTI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI_POS                               RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_CDSI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI_POS                               RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_TORI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI_POS                               RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_SORI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_NOTIFY_DCGI (rwh) */
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_DCGI_POS                               RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_IRQ_NOTIFY_DCGI_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_PDI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_PDI_IRQ_EN_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_EN_PDI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_PEI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_PEI_IRQ_EN_POS                             RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_IRQ_EN_PEI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TINI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TINI_IRQ_EN_POS                            RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_IRQ_EN_TINI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TAXI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TAXI_IRQ_EN_POS                            RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_IRQ_EN_TAXI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_SISI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_SISI_IRQ_EN_POS                            RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_IRQ_EN_SISI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TISI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TISI_IRQ_EN_POS                            RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_IRQ_EN_TISI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_MSI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_MSI_IRQ_EN_POS                             RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_IRQ_EN_MSI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_MTI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_MTI_IRQ_EN_POS                             RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_IRQ_EN_MTI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_SASI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_SASI_IRQ_EN_POS                            RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_IRQ_EN_SASI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TASI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TASI_IRQ_EN_POS                            RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_IRQ_EN_TASI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_PWI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_PWI_IRQ_EN_POS                             RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_IRQ_EN_PWI_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_W2I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_W2I_IRQ_EN_POS                             RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_IRQ_EN_W2I_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_W1I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_W1I_IRQ_EN_POS                             RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_IRQ_EN_W1I_IRQ_EN_LEN                             RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_GL1I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_GL1I_IRQ_EN_POS                            RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_IRQ_EN_GL1I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_LL1I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_LL1I_IRQ_EN_POS                            RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_IRQ_EN_LL1I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_EI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_EI_IRQ_EN_POS                              RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_IRQ_EN_EI_IRQ_EN_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_GL2I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_GL2I_IRQ_EN_POS                            RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_IRQ_EN_GL2I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_LL2I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_LL2I_IRQ_EN_POS                            RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_IRQ_EN_LL2I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE0I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE0I_IRQ_EN_POS                            RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE0I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE1I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE1I_IRQ_EN_POS                            RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE1I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE2I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE2I_IRQ_EN_POS                            RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE2I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE3I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE3I_IRQ_EN_POS                            RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE3I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TE4I_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TE4I_IRQ_EN_POS                            RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_IRQ_EN_TE4I_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_CDTI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_CDTI_IRQ_EN_POS                            RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_IRQ_EN_CDTI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_CDSI_IRQ_EN (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_CDSI_IRQ_EN_POS                            RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_IRQ_EN_CDSI_IRQ_EN_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_TORI (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_TORI_POS                                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_EN_TORI_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_SORI (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_SORI_POS                                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_EN_SORI_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_EN_DCGI (rw) */
#define RBA_REG_GTM_DPLL_IRQ_EN_DCGI_POS                                   RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_IRQ_EN_DCGI_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PDI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PDI_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PDI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PEI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PEI_POS                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PEI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TINI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TINI_POS                          RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TINI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TAXI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TAXI_POS                          RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TAXI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SISI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SISI_POS                          RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SISI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TISI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TISI_POS                          RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TISI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MSI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MSI_POS                           RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MSI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MTI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MTI_POS                           RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_MTI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SASI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SASI_POS                          RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SASI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TASI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TASI_POS                          RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TASI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PWI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PWI_POS                           RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_PWI_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W2I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W2I_POS                           RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W2I_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W1I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W1I_POS                           RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_W1I_LEN                           RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL1I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL1I_POS                          RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL1I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL1I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL1I_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL1I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_EI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_EI_POS                            RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_EI_LEN                            RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL2I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL2I_POS                          RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_GL2I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL2I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL2I_POS                          RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_LL2I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE0I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE0I_POS                          RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE0I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE1I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE1I_POS                          RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE1I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE2I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE2I_POS                          RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE2I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE3I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE3I_POS                          RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE3I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE4I (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE4I_POS                          RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TE4I_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDTI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDTI_POS                          RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDTI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDSI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDSI_POS                          RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_CDSI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TORI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TORI_POS                          RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_TORI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SORI (w) */
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SORI_POS                          RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_IRQ_FORCINT_TRG_SORI_LEN                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_DPLL_IRQ_MODE_IRQ_MODE_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_IRQ_MODE_IRQ_MODE_LEN                             RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_ID_PMTR_0_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_0_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_0_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_1_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_1_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_1_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_2_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_2_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_2_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_3_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_3_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_3_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_4_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_4_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_4_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_5_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_5_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_5_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_6_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_6_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_6_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_7_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_7_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_7_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_8_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_8_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_8_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_9_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_9_ID_PMTR_X_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_9_ID_PMTR_X_LEN                           RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_10_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_10_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_10_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_11_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_11_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_11_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_12_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_12_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_12_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_13_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_13_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_13_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_14_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_14_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_14_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_15_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_15_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_15_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_16_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_16_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_16_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_17_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_17_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_17_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_18_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_18_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_18_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_19_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_19_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_19_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_20_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_20_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_20_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_21_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_21_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_21_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_22_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_22_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_22_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_ID_PMTR_23_ID_PMTR_X (rw) */
#define RBA_REG_GTM_DPLL_ID_PMTR_23_ID_PMTR_X_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ID_PMTR_23_ID_PMTR_X_LEN                          RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_INC_CNT1_INC_CNT1 (rw) */
#define RBA_REG_GTM_DPLL_INC_CNT1_INC_CNT1_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_INC_CNT1_INC_CNT1_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_INC_CNT2_INC_CNT2 (rw) */
#define RBA_REG_GTM_DPLL_INC_CNT2_INC_CNT2_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_INC_CNT2_INC_CNT2_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_EXT (rw) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_EXT_POS                           RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_EXT_LEN                           RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS (rwh) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS_POS                        RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_STATUS_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD (rw) */
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD_POS                           RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APT_SYNC_APT_2B_OLD_LEN                           RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT (rw) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT_POS                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_EXT_LEN                          RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS (rwh) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS_POS                       RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_STATUS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_OLD (rw) */
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_OLD_POS                          RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_DPLL_APS_SYNC_APS_1C2_OLD_LEN                          RBA_REG_GTM_UL(6)

/* RBA_REG_GTM_TBU_TS0_T_TBU_TS0_T (rw) */
#define RBA_REG_GTM_TBU_TS0_T_TBU_TS0_T_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_TS0_T_TBU_TS0_T_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_TBU_TS0_S_TBU_TS0_S (rw) */
#define RBA_REG_GTM_TBU_TS0_S_TBU_TS0_S_POS                                RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_TBU_TS0_S_TBU_TS0_S_LEN                                RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ADD_IN_LD1_ADD_IN_LD_1 (rw) */
#define RBA_REG_GTM_ADD_IN_LD1_ADD_IN_LD_1_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADD_IN_LD1_ADD_IN_LD_1_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_ADD_IN_LD2_ADD_IN_LD_2 (rw) */
#define RBA_REG_GTM_ADD_IN_LD2_ADD_IN_LD_2_POS                             RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_ADD_IN_LD2_ADD_IN_LD_2_LEN                             RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_0_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_0_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_0_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_1_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_1_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_1_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_2_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_2_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_2_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_3_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_3_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_3_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_4_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_4_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_4_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_5_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_5_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_5_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_6_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_6_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_6_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_7_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_7_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_7_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_8_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_8_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_8_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_9_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_9_TSAC_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_9_TSAC_LEN                                    RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_10_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_10_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_10_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_11_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_11_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_11_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_12_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_12_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_12_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_13_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_13_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_13_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_14_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_14_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_14_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_15_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_15_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_15_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_16_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_16_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_16_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_17_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_17_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_17_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_18_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_18_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_18_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_19_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_19_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_19_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_20_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_20_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_20_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_21_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_21_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_21_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_22_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_22_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_22_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_TSA_23_TSAC (rw) */
#define RBA_REG_GTM_DPLL_TSA_23_TSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_TSA_23_TSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_0_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_0_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_0_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_1_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_1_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_1_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_2_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_2_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_2_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_3_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_3_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_3_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_4_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_4_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_4_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_5_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_5_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_5_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_6_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_6_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_6_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_7_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_7_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_7_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_8_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_8_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_8_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_9_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_9_PSAC_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_9_PSAC_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_10_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_10_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_10_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_11_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_11_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_11_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_12_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_12_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_12_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_13_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_13_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_13_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_14_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_14_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_14_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_15_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_15_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_15_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_16_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_16_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_16_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_17_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_17_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_17_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_18_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_18_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_18_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_19_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_19_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_19_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_20_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_20_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_20_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_21_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_21_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_21_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_22_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_22_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_22_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_PSAC_23_PSAC (rw) */
#define RBA_REG_GTM_DPLL_PSAC_23_PSAC_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_PSAC_23_PSAC_LEN                                  RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_DPLL_ACB_0_ACBJ_0 (rw) */
#define RBA_REG_GTM_DPLL_ACB_0_ACBJ_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_0_ACBJ_0_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_0_ACBJ_1 (rw) */
#define RBA_REG_GTM_DPLL_ACB_0_ACBJ_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_0_ACBJ_1_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_0_ACBJ_2 (rw) */
#define RBA_REG_GTM_DPLL_ACB_0_ACBJ_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_0_ACBJ_2_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_0_ACBJ_3 (rw) */
#define RBA_REG_GTM_DPLL_ACB_0_ACBJ_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_0_ACBJ_3_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_1_ACBJ_0 (rw) */
#define RBA_REG_GTM_DPLL_ACB_1_ACBJ_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_1_ACBJ_0_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_1_ACBJ_1 (rw) */
#define RBA_REG_GTM_DPLL_ACB_1_ACBJ_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_1_ACBJ_1_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_1_ACBJ_2 (rw) */
#define RBA_REG_GTM_DPLL_ACB_1_ACBJ_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_1_ACBJ_2_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_1_ACBJ_3 (rw) */
#define RBA_REG_GTM_DPLL_ACB_1_ACBJ_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_1_ACBJ_3_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_2_ACBJ_0 (rw) */
#define RBA_REG_GTM_DPLL_ACB_2_ACBJ_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_2_ACBJ_0_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_2_ACBJ_1 (rw) */
#define RBA_REG_GTM_DPLL_ACB_2_ACBJ_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_2_ACBJ_1_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_2_ACBJ_2 (rw) */
#define RBA_REG_GTM_DPLL_ACB_2_ACBJ_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_2_ACBJ_2_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_2_ACBJ_3 (rw) */
#define RBA_REG_GTM_DPLL_ACB_2_ACBJ_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_2_ACBJ_3_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_3_ACBJ_0 (rw) */
#define RBA_REG_GTM_DPLL_ACB_3_ACBJ_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_3_ACBJ_0_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_3_ACBJ_1 (rw) */
#define RBA_REG_GTM_DPLL_ACB_3_ACBJ_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_3_ACBJ_1_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_3_ACBJ_2 (rw) */
#define RBA_REG_GTM_DPLL_ACB_3_ACBJ_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_3_ACBJ_2_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_3_ACBJ_3 (rw) */
#define RBA_REG_GTM_DPLL_ACB_3_ACBJ_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_3_ACBJ_3_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_4_ACBJ_0 (rw) */
#define RBA_REG_GTM_DPLL_ACB_4_ACBJ_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_4_ACBJ_0_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_4_ACBJ_1 (rw) */
#define RBA_REG_GTM_DPLL_ACB_4_ACBJ_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_4_ACBJ_1_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_4_ACBJ_2 (rw) */
#define RBA_REG_GTM_DPLL_ACB_4_ACBJ_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_4_ACBJ_2_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_4_ACBJ_3 (rw) */
#define RBA_REG_GTM_DPLL_ACB_4_ACBJ_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_4_ACBJ_3_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_5_ACBJ_0 (rw) */
#define RBA_REG_GTM_DPLL_ACB_5_ACBJ_0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_ACB_5_ACBJ_0_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_5_ACBJ_1 (rw) */
#define RBA_REG_GTM_DPLL_ACB_5_ACBJ_1_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_ACB_5_ACBJ_1_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_5_ACBJ_2 (rw) */
#define RBA_REG_GTM_DPLL_ACB_5_ACBJ_2_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_ACB_5_ACBJ_2_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_ACB_5_ACBJ_3 (rw) */
#define RBA_REG_GTM_DPLL_ACB_5_ACBJ_3_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_ACB_5_ACBJ_3_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_MLT_LEN                     RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP_POS                     RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IFP_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_SNU (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_SNU_POS                     RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_SNU_LEN                     RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_TNU (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_TNU_POS                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_TNU_LEN                     RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMS (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMS_POS                     RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMS_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT_POS                     RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_AMT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDS (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDS_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDS_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_IDT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_SEN (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_SEN_POS                     RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_SEN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_TEN (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_TEN_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_TEN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO_POS                     RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_TRIGGER_RMO_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_MLT (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_MLT_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_MLT_LEN                       RBA_REG_GTM_UL(10)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP_POS                       RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IFP_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_SNU (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_SNU_POS                       RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_SNU_LEN                       RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_TNU (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_TNU_POS                       RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_TNU_LEN                       RBA_REG_GTM_UL(9)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS_POS                       RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMT (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMT_POS                       RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_AMT_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS_POS                       RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDS_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDT (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDT_POS                       RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_IDT_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_SEN (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_SEN_POS                       RBA_REG_GTM_UL(29)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_SEN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_TEN (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_TEN_POS                       RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_TEN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO (r) */
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO_POS                       RBA_REG_GTM_UL(31)
#define RBA_REG_GTM_DPLL_CTRL_0_SHADOW_STATE_RMO_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO_POS                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DMO_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DEN (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DEN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DEN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA_POS                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_COA_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT_POS                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PIT_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1 (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1_POS                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1 (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1_POS                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1 (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1_POS                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM1_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE2 (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE2_POS                    RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SGE2_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM2 (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM2_POS                    RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_DLM2_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM2 (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM2_POS                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_PCM2_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SYN_NS (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SYN_NS_POS                  RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SYN_NS_LEN                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SYN_NT (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SYN_NT_POS                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SYN_NT_LEN                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SWR (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SWR_POS                     RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SWR_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SYSF (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SYSF_POS                    RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SYSF_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_TS0_HRS (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_TS0_HRS_POS                 RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_TS0_HRS_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_TS0_HRT (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_TS0_HRT_POS                 RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_TS0_HRT_LEN                 RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SMC (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SMC_POS                     RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SMC_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SSL (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SSL_POS                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_SSL_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_TSL (r) */
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_TSL_POS                     RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_CTRL_1_SHADOW_TRIGGER_TSL_LEN                     RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DMO (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DMO_POS                       RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DMO_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DEN (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DEN_POS                       RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DEN_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_COA (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_COA_POS                       RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_COA_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PIT (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PIT_POS                       RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PIT_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE1 (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE1_POS                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM1 (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM1_POS                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM1 (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM1_POS                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM1_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE2 (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE2_POS                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SGE2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM2 (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM2_POS                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_DLM2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM2 (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM2_POS                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_PCM2_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYN_NS (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYN_NS_POS                    RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYN_NS_LEN                    RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYN_NT (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYN_NT_POS                    RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYN_NT_LEN                    RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SWR (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SWR_POS                       RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SWR_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYSF (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYSF_POS                      RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SYSF_LEN                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_TS0_HRS (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_TS0_HRS_POS                   RBA_REG_GTM_UL(25)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_TS0_HRS_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_TS0_HRT (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_TS0_HRT_POS                   RBA_REG_GTM_UL(26)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_TS0_HRT_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SMC (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SMC_POS                       RBA_REG_GTM_UL(27)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SMC_LEN                       RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SSL (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SSL_POS                       RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_SSL_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_TSL (r) */
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_TSL_POS                       RBA_REG_GTM_UL(30)
#define RBA_REG_GTM_DPLL_CRTL_1_SHADOW_STATE_TSL_LEN                       RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1A (r) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1A_POS                               RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1A_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_1B (r) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1B_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_1B_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_2 (r) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_2_POS                                RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_2_LEN                                RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM (w) */
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM_POS                              RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_DPLL_RAM_INI_INIT_RAM_LEN                              RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_EN (rw) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_EN_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_CTRL_EN_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_IRQ (r) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_IRQ_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_CTRL_IRQ_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_ERR (r) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_ERR_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_CTRL_ERR_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CY (r) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CY_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CY_LEN                                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_Z (r) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_Z_POS                                    RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CHy_CTRL_Z_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_V (r) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_V_POS                                    RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_CHy_CTRL_V_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_N (r) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_N_POS                                    RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_CHy_CTRL_N_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CAT (r) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CAT_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CAT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_CWT (r) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_CWT_POS                                  RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_CHy_CTRL_CWT_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT (r) */
#define RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT_POS                               RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CHy_CTRL_SP_CNT_LEN                               RBA_REG_GTM_UL(3)

/* RBA_REG_GTM_MCSx_CHy_PC_PC (rw) */
#define RBA_REG_GTM_MCSx_CHy_PC_PC_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_PC_PC_LEN                                     RBA_REG_GTM_UL(14)

/* RBA_REG_GTM_MCSx_CHy_R0_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHy_R0_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R0_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R1_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHy_R1_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R1_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R2_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHy_R2_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R2_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R3_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHy_R3_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R3_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R4_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHy_R4_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R4_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R5_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHy_R5_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R5_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R6_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHy_R6_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R6_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_R7_DATA (rw) */
#define RBA_REG_GTM_MCSx_CHy_R7_DATA_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_R7_DATA_LEN                                   RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB0 (r) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB0_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB0_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB1 (r) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB1_POS                                  RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB1_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB2 (r) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB2_POS                                  RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB2_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB3 (r) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB3_POS                                  RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB3_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_ACB_ACB4 (r) */
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB4_POS                                  RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CHy_ACB_ACB4_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ (rwh) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ_POS                        RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MCS_IRQ_LEN                        RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ (rwh) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ_POS                    RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_STK_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ (rwh) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ_POS                    RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_NOTIFY_MEM_ERR_IRQ_LEN                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_MCS_IRQ_EN (rw) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MCS_IRQ_EN_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MCS_IRQ_EN_LEN                         RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_STK_ERR_IRQ_EN (rw) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_STK_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_STK_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_EN_MEM_ERR_IRQ_EN (rw) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MEM_ERR_IRQ_EN_POS                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_EN_MEM_ERR_IRQ_EN_LEN                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ (w) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ_POS                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MCS_IRQ_LEN                   RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ (w) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ_POS               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_STK_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ (w) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ_POS               RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CHy_IRQ_FORCINT_TRG_MEM_ERR_IRQ_LEN               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CHy_IRQ_MODE_IRQ_MODE (rw) */
#define RBA_REG_GTM_MCSx_CHy_IRQ_MODE_IRQ_MODE_POS                         RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CHy_IRQ_MODE_IRQ_MODE_LEN                         RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_MCSx_CTRL_SCHED (rw) */
#define RBA_REG_GTM_MCSx_CTRL_SCHED_POS                                    RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CTRL_SCHED_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRL_HLT_SP_OFL (rw) */
#define RBA_REG_GTM_MCSx_CTRL_HLT_SP_OFL_POS                               RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CTRL_HLT_SP_OFL_LEN                               RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRL_RAM_RST (r) */
#define RBA_REG_GTM_MCSx_CTRL_RAM_RST_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_CTRL_RAM_RST_LEN                                  RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG0 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_CTRG_TRG0_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG1 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG1_POS                                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_CTRG_TRG1_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG2 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG2_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_CTRG_TRG2_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG3 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG3_POS                                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_CTRG_TRG3_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG4 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG4_POS                                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_CTRG_TRG4_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG5 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG5_POS                                     RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_CTRG_TRG5_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG6 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG6_POS                                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_CTRG_TRG6_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG7 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG7_POS                                     RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_CTRG_TRG7_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG8 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG8_POS                                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_CTRG_TRG8_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG9 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG9_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_CTRG_TRG9_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG10 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG10_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSx_CTRG_TRG10_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG11 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG11_POS                                    RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MCSx_CTRG_TRG11_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG12 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG12_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCSx_CTRG_TRG12_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG13 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG13_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MCSx_CTRG_TRG13_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG14 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG14_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCSx_CTRG_TRG14_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_CTRG_TRG15 (rw) */
#define RBA_REG_GTM_MCSx_CTRG_TRG15_POS                                    RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MCSx_CTRG_TRG15_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG0 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_STRG_TRG0_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG1 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG1_POS                                     RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_STRG_TRG1_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG2 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG2_POS                                     RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_STRG_TRG2_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG3 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG3_POS                                     RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_STRG_TRG3_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG4 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG4_POS                                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_STRG_TRG4_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG5 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG5_POS                                     RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_STRG_TRG5_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG6 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG6_POS                                     RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_STRG_TRG6_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG7 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG7_POS                                     RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_STRG_TRG7_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG8 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG8_POS                                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_STRG_TRG8_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG9 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG9_POS                                     RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_STRG_TRG9_LEN                                     RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG10 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG10_POS                                    RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSx_STRG_TRG10_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG11 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG11_POS                                    RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MCSx_STRG_TRG11_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG12 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG12_POS                                    RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCSx_STRG_TRG12_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG13 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG13_POS                                    RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MCSx_STRG_TRG13_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG14 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG14_POS                                    RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCSx_STRG_TRG14_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_STRG_TRG15 (rw) */
#define RBA_REG_GTM_MCSx_STRG_TRG15_POS                                    RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MCSx_STRG_TRG15_LEN                                    RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST0 (w) */
#define RBA_REG_GTM_MCSx_RST_RST0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_RST_RST0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST1 (w) */
#define RBA_REG_GTM_MCSx_RST_RST1_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_RST_RST1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST2 (w) */
#define RBA_REG_GTM_MCSx_RST_RST2_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_RST_RST2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST3 (w) */
#define RBA_REG_GTM_MCSx_RST_RST3_POS                                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_RST_RST3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST4 (w) */
#define RBA_REG_GTM_MCSx_RST_RST4_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_RST_RST4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST5 (w) */
#define RBA_REG_GTM_MCSx_RST_RST5_POS                                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_RST_RST5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST6 (w) */
#define RBA_REG_GTM_MCSx_RST_RST6_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_RST_RST6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_RST7 (w) */
#define RBA_REG_GTM_MCSx_RST_RST7_POS                                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_RST_RST7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT0 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CAT0_POS                                      RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MCSx_RST_CAT0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT1 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CAT1_POS                                      RBA_REG_GTM_UL(9)
#define RBA_REG_GTM_MCSx_RST_CAT1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT2 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CAT2_POS                                      RBA_REG_GTM_UL(10)
#define RBA_REG_GTM_MCSx_RST_CAT2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT3 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CAT3_POS                                      RBA_REG_GTM_UL(11)
#define RBA_REG_GTM_MCSx_RST_CAT3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT4 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CAT4_POS                                      RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_MCSx_RST_CAT4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT5 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CAT5_POS                                      RBA_REG_GTM_UL(13)
#define RBA_REG_GTM_MCSx_RST_CAT5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT6 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CAT6_POS                                      RBA_REG_GTM_UL(14)
#define RBA_REG_GTM_MCSx_RST_CAT6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CAT7 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CAT7_POS                                      RBA_REG_GTM_UL(15)
#define RBA_REG_GTM_MCSx_RST_CAT7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT0 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CWT0_POS                                      RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MCSx_RST_CWT0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT1 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CWT1_POS                                      RBA_REG_GTM_UL(17)
#define RBA_REG_GTM_MCSx_RST_CWT1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT2 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CWT2_POS                                      RBA_REG_GTM_UL(18)
#define RBA_REG_GTM_MCSx_RST_CWT2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT3 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CWT3_POS                                      RBA_REG_GTM_UL(19)
#define RBA_REG_GTM_MCSx_RST_CWT3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT4 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CWT4_POS                                      RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_MCSx_RST_CWT4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT5 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CWT5_POS                                      RBA_REG_GTM_UL(21)
#define RBA_REG_GTM_MCSx_RST_CWT5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT6 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CWT6_POS                                      RBA_REG_GTM_UL(22)
#define RBA_REG_GTM_MCSx_RST_CWT6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_RST_CWT7 (rwh) */
#define RBA_REG_GTM_MCSx_RST_CWT7_POS                                      RBA_REG_GTM_UL(23)
#define RBA_REG_GTM_MCSx_RST_CWT7_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR0 (rwh) */
#define RBA_REG_GTM_MCSx_ERR_ERR0_POS                                      RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MCSx_ERR_ERR0_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR1 (rwh) */
#define RBA_REG_GTM_MCSx_ERR_ERR1_POS                                      RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_MCSx_ERR_ERR1_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR2 (rwh) */
#define RBA_REG_GTM_MCSx_ERR_ERR2_POS                                      RBA_REG_GTM_UL(2)
#define RBA_REG_GTM_MCSx_ERR_ERR2_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR3 (rwh) */
#define RBA_REG_GTM_MCSx_ERR_ERR3_POS                                      RBA_REG_GTM_UL(3)
#define RBA_REG_GTM_MCSx_ERR_ERR3_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR4 (rwh) */
#define RBA_REG_GTM_MCSx_ERR_ERR4_POS                                      RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_MCSx_ERR_ERR4_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR5 (rwh) */
#define RBA_REG_GTM_MCSx_ERR_ERR5_POS                                      RBA_REG_GTM_UL(5)
#define RBA_REG_GTM_MCSx_ERR_ERR5_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR6 (rwh) */
#define RBA_REG_GTM_MCSx_ERR_ERR6_POS                                      RBA_REG_GTM_UL(6)
#define RBA_REG_GTM_MCSx_ERR_ERR6_LEN                                      RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_MCSx_ERR_ERR7 (rwh) */
#define RBA_REG_GTM_MCSx_ERR_ERR7_POS                                      RBA_REG_GTM_UL(7)
#define RBA_REG_GTM_MCSx_ERR_ERR7_LEN                                      RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_CANOUTSEL_SEL0 (rw) */
#define RBA_REG_GTM_CANOUTSEL_SEL0_POS                                     RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_CANOUTSEL_SEL0_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL1 (rw) */
#define RBA_REG_GTM_CANOUTSEL_SEL1_POS                                     RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_CANOUTSEL_SEL1_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL2 (rw) */
#define RBA_REG_GTM_CANOUTSEL_SEL2_POS                                     RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_CANOUTSEL_SEL2_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL3 (rw) */
#define RBA_REG_GTM_CANOUTSEL_SEL3_POS                                     RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_CANOUTSEL_SEL3_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL4 (rw) */
#define RBA_REG_GTM_CANOUTSEL_SEL4_POS                                     RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_CANOUTSEL_SEL4_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL5 (rw) */
#define RBA_REG_GTM_CANOUTSEL_SEL5_POS                                     RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_CANOUTSEL_SEL5_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL6 (rw) */
#define RBA_REG_GTM_CANOUTSEL_SEL6_POS                                     RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_CANOUTSEL_SEL6_LEN                                     RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_CANOUTSEL_SEL7 (rw) */
#define RBA_REG_GTM_CANOUTSEL_SEL7_POS                                     RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_CANOUTSEL_SEL7_LEN                                     RBA_REG_GTM_UL(4)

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

/* RBA_REG_GTM_PSI5SOUTSEL_SEL0 (rw) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL0_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL1 (rw) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL1_POS                                   RBA_REG_GTM_UL(4)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL1_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL2 (rw) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL2_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL2_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL3 (rw) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL3_POS                                   RBA_REG_GTM_UL(12)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL3_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL4 (rw) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL4_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL4_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL5 (rw) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL5_POS                                   RBA_REG_GTM_UL(20)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL5_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL6 (rw) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL6_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL6_LEN                                   RBA_REG_GTM_UL(4)

/* RBA_REG_GTM_PSI5SOUTSEL_SEL7 (rw) */
#define RBA_REG_GTM_PSI5SOUTSEL_SEL7_POS                                   RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_PSI5SOUTSEL_SEL7_LEN                                   RBA_REG_GTM_UL(4)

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

/* RBA_REG_GTM_OTBU0T_CV (rw) */
#define RBA_REG_GTM_OTBU0T_CV_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTBU0T_CV_LEN                                          RBA_REG_GTM_UL(27)

/* RBA_REG_GTM_OTBU0T_CM (rw) */
#define RBA_REG_GTM_OTBU0T_CM_POS                                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OTBU0T_CM_LEN                                          RBA_REG_GTM_UL(2)

/* RBA_REG_GTM_OTBU1T_CV (rw) */
#define RBA_REG_GTM_OTBU1T_CV_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTBU1T_CV_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_OTBU1T_EN (rw) */
#define RBA_REG_GTM_OTBU1T_EN_POS                                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OTBU1T_EN_LEN                                          RBA_REG_GTM_UL(1)

/* RBA_REG_GTM_OTBU2T_CV (rw) */
#define RBA_REG_GTM_OTBU2T_CV_POS                                          RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_OTBU2T_CV_LEN                                          RBA_REG_GTM_UL(24)

/* RBA_REG_GTM_OTBU2T_EN (rw) */
#define RBA_REG_GTM_OTBU2T_EN_POS                                          RBA_REG_GTM_UL(28)
#define RBA_REG_GTM_OTBU2T_EN_LEN                                          RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_ODA_DREN (rw) */
#define RBA_REG_GTM_ODA_DREN_POS                                           RBA_REG_GTM_UL(1)
#define RBA_REG_GTM_ODA_DREN_LEN                                           RBA_REG_GTM_UL(1)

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

/* RBA_REG_GTM_MSCSETxCON0_SEL0 (rw) */
#define RBA_REG_GTM_MSCSETxCON0_SEL0_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCSETxCON0_SEL0_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON0_SEL1 (rw) */
#define RBA_REG_GTM_MSCSETxCON0_SEL1_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCSETxCON0_SEL1_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON0_SEL2 (rw) */
#define RBA_REG_GTM_MSCSETxCON0_SEL2_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCSETxCON0_SEL2_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON0_SEL3 (rw) */
#define RBA_REG_GTM_MSCSETxCON0_SEL3_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCSETxCON0_SEL3_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON1_SEL4 (rw) */
#define RBA_REG_GTM_MSCSETxCON1_SEL4_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCSETxCON1_SEL4_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON1_SEL5 (rw) */
#define RBA_REG_GTM_MSCSETxCON1_SEL5_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCSETxCON1_SEL5_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON1_SEL6 (rw) */
#define RBA_REG_GTM_MSCSETxCON1_SEL6_POS                                   RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCSETxCON1_SEL6_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON1_SEL7 (rw) */
#define RBA_REG_GTM_MSCSETxCON1_SEL7_POS                                   RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCSETxCON1_SEL7_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON2_SEL8 (rw) */
#define RBA_REG_GTM_MSCSETxCON2_SEL8_POS                                   RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCSETxCON2_SEL8_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON2_SEL9 (rw) */
#define RBA_REG_GTM_MSCSETxCON2_SEL9_POS                                   RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCSETxCON2_SEL9_LEN                                   RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON2_SEL10 (rw) */
#define RBA_REG_GTM_MSCSETxCON2_SEL10_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCSETxCON2_SEL10_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON2_SEL11 (rw) */
#define RBA_REG_GTM_MSCSETxCON2_SEL11_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCSETxCON2_SEL11_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON3_SEL12 (rw) */
#define RBA_REG_GTM_MSCSETxCON3_SEL12_POS                                  RBA_REG_GTM_UL(0)
#define RBA_REG_GTM_MSCSETxCON3_SEL12_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON3_SEL13 (rw) */
#define RBA_REG_GTM_MSCSETxCON3_SEL13_POS                                  RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_MSCSETxCON3_SEL13_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON3_SEL14 (rw) */
#define RBA_REG_GTM_MSCSETxCON3_SEL14_POS                                  RBA_REG_GTM_UL(16)
#define RBA_REG_GTM_MSCSETxCON3_SEL14_LEN                                  RBA_REG_GTM_UL(5)

/* RBA_REG_GTM_MSCSETxCON3_SEL15 (rw) */
#define RBA_REG_GTM_MSCSETxCON3_SEL15_POS                                  RBA_REG_GTM_UL(24)
#define RBA_REG_GTM_MSCSETxCON3_SEL15_LEN                                  RBA_REG_GTM_UL(5)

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
