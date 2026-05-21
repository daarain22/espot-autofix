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

#ifndef RBA_SRC_IFX_DEV3_H
#define RBA_SRC_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SRC_UL(x) x##UL

typedef struct
{
    volatile uint32 TX;
    volatile uint32 RX;
    volatile uint32 ERR;

} rba_Reg_SRC_Asclin_TxRx_tst;

typedef struct
{
    volatile uint32 TX;
    volatile uint32 RX;
    volatile uint32 ERR;
    volatile uint32 PT;
    volatile uint32 HC;
    volatile uint32 U;
} rba_Reg_SRC_Qspi_TxRx_tst;

typedef struct
{
    volatile uint32 SR0;
    volatile uint32 SR1;
    volatile uint32 SR2;
    volatile uint32 SR3;
} rba_Reg_SRC_Srvreq_tst;

typedef struct
{
    volatile uint32 SRM;
    volatile uint32 SRA;
} rba_Reg_SRC_Dsadc_Srv_tst;

typedef struct
{
    volatile uint32 SBSRC;
} rba_Reg_SRC_Cpu_Sbsrc_tst;

typedef struct
{
    volatile uint32 BREQ;
    volatile uint32 LBREQ;
    volatile uint32 SREQ;
    volatile uint32 LSREQ;
    volatile uint32 ERR;
    volatile uint32 P;
} rba_Reg_SRC_I2c_tst;
typedef struct
{
    volatile uint32 CIRQ;
    volatile uint32 T2;
    volatile uint32 T3;
    volatile uint32 T4;
    volatile uint32 T5;
    volatile uint32 T6;
} rba_Reg_SRC_Gpt12_tst;

typedef struct
{
    volatile uint32 SR0;
    volatile uint32 SR1;
} rba_Reg_SRC_Stm_tst;

typedef struct
{
    volatile uint32 CH[8];
    volatile uint32 RESERVED[56];

} rba_Reg_SRC_Sb_Sdmame_tst;

typedef struct
{
    volatile uint32 CH[24];
    volatile uint32 RESERVED[40];

} rba_Reg_SRC_Sb_Dmame_tst;

typedef struct
{
    rba_Reg_SRC_Sb_Sdmame_tst      SB[2];
} rba_Reg_SRC_Sdmame_tst;

typedef struct
{
    rba_Reg_SRC_Sb_Dmame_tst       SB[2];
} rba_Reg_SRC_Dmame_tst;

typedef struct
{
    volatile uint32 INT[2];
    volatile uint32 TINT[2];
    volatile uint32 NDAT[2];
    volatile uint32 MBSC[2];
    volatile uint32 OBUSY;
    volatile uint32 IBUSY;
} rba_Reg_SRC_Eray_tst;

typedef struct
{
    volatile uint32 IRQ;
} rba_Reg_SRC_Spe_tst;

typedef struct
{
    volatile uint32 SORI;
    volatile uint32 TORI;
    volatile uint32 CDSI;
    volatile uint32 CDTI;
    volatile uint32 TE4;
    volatile uint32 TE3;
    volatile uint32 TE2;
    volatile uint32 TE1;
    volatile uint32 TE0;
    volatile uint32 LL2;
    volatile uint32 GL2;
    volatile uint32 E;
    volatile uint32 LL1;
    volatile uint32 GL1;
    volatile uint32 W1;
    volatile uint32 W2;
    volatile uint32 PW;
    volatile uint32 TAS;
    volatile uint32 SAS;
    volatile uint32 MT;
    volatile uint32 MS;
    volatile uint32 TIS;
    volatile uint32 SIS;
    volatile uint32 TAX;
    volatile uint32 TIN;
    volatile uint32 PE;
    volatile uint32 PD;
} rba_Reg_SRC_Dpll_tst;

typedef struct
{
    volatile uint32 AEIIRQ;
    volatile uint32 ARUIRQ[3];
    volatile uint32 RESERVED0[1];
    volatile uint32 BRCIRQ;
    volatile uint32 CMPIRQ;
    rba_Reg_SRC_Spe_tst            SPE[2];
    volatile uint32 PSM[8];
    volatile uint32 RESERVED1[24];
    rba_Reg_SRC_Dpll_tst           DPLL;
    volatile uint32 RESERVED2[28];
    volatile uint32 TIM[4][8];
    volatile uint32 RESERVED3[96];
    volatile uint32 MCS[4][8];
    volatile uint32 RESERVED4[96];
    volatile uint32 TOM[3][8];
    volatile uint32 RESERVED5[104];
    volatile uint32 ATOM[5][4];
    volatile uint32    RESERVED6[76];
    volatile uint32 MCSW[4][2];

} rba_Reg_SRC_Gtm_tst;

typedef struct
{
    volatile uint32 COK;
    volatile uint32 RDI;
    volatile uint32 ERR;
    volatile uint32 TRG;
} rba_Reg_SRC_Hssl_tst;

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SRC on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    rba_Reg_SRC_Cpu_Sbsrc_tst      CPU[3];
    volatile uint32 RESERVED0[5];                                    //[0xF003800C...0xF003801F] : reserved space
    volatile uint32 EMEM;                                            //[0xF0038020] : Emulation Memory Service Request
    volatile uint32 AGBT;                                            //[0xF0038024] : AGBT Service Request
    volatile uint32 RESERVED1[6];                                    //[0xF0038028...0xF003803F] : reserved space
    volatile uint32 BCUSPBSBSRC;                                     //[0xF0038040] : Bus Control Unit SPB Service Request
    volatile uint32 RESERVED2[1];                                    //[0xF0038044...0xF0038047] : reserved space
    volatile uint32 XBARSRC;                                         //[0xF0038048] : XBAR_SRI Service Request
    volatile uint32 RESERVED3[1];                                    //[0xF003804C...0xF003804F] : reserved space
    volatile uint32 CERBERUS[2];                                     //[0xF0038050...0xF0038054] : Cerberus Service Request 0
    volatile uint32 RESERVED4[10];                                   //[0xF0038058...0xF003807F] : reserved space
    rba_Reg_SRC_Asclin_TxRx_tst    ASCLIN[4];
    volatile uint32 RESERVED5[56];                                   //[0xF00380B0...0xF003818F] : reserved space
    rba_Reg_SRC_Qspi_TxRx_tst      QSPI[5];
    volatile uint32 RESERVED6[34];                                   //[0xF0038208...0xF003828F] : reserved space
    volatile uint32 HSCT;                                            //[0xF0038290] : HSCT Service Request
    volatile uint32 RESERVED7[3];                                    //[0xF0038294...0xF003829F] : reserved space
    rba_Reg_SRC_Hssl_tst           HSSL[4];
    volatile uint32 HSSLEXI;                                         //[0xF00382E0] : Exception Service Request
    volatile uint32 RESERVED8[7];                                    //[0xF00382E4...0xF00382FF] : reserved space
    rba_Reg_SRC_I2c_tst            I2C[1];
    volatile uint32 RESERVED9[14];                                   //[0xF0038318...0xF003834F] : reserved space
    volatile uint32 SENT[10];                                        //[0xF0038350...0xF0038374] : SENT TRIG0 Service Request
    volatile uint32 RESERVED10[26];                                  //[0xF0038378...0xF00383DF] : reserved space
    rba_Reg_SRC_Srvreq_tst         MSC[2];
    volatile uint32 RESERVED11[8];                                   //[0xF0038400...0xF003841F] : reserved space
    rba_Reg_SRC_Srvreq_tst         CCU6[4];
    rba_Reg_SRC_Gpt12_tst          GPT12[2];
    rba_Reg_SRC_Stm_tst            STM[3];
    volatile uint32 RESERVED12[2];                                   //[0xF00384A8...0xF00384AF] : reserved space
    volatile uint32 FCE;                                             //[0xF00384B0] : FCE Error Service Request
    volatile uint32 RESERVED13[7];                                   //[0xF00384B4...0xF00384CF] : reserved space
    volatile uint32 SDMAME[2];                                       //[0xF00384D0...0xF00384D4] : SDMA Move Engine 0 Service Request
    volatile uint32 DMAME[2];                                        //[0xF00384D8...0xF00384DC] : DMA Move Engine 0 Service Request
    volatile uint32 RESERVED14[4];                                   //[0xF00384E0...0xF00384EF] : reserved space
    rba_Reg_SRC_Sdmame_tst         SDMA;
    rba_Reg_SRC_Dmame_tst          DMA;
    volatile uint32 ETH;                                             //[0xF00388F0] : Ethernet Service Request
    volatile uint32 RESERVED15[3];                                   //[0xF00388F4...0xF00388FF] : reserved space
    volatile uint32 CANINT[16];                                      //[0xF0038900...0xF003893C] : MULTICAN+ Service Request 0
    volatile uint32 RESERVED16[16];                                  //[0xF0038940...0xF003897F] : reserved space
    rba_Reg_SRC_Srvreq_tst         VADCG[8];
    volatile uint32 RESERVED17[40];                                  //[0xF0038A00...0xF0038A9F] : reserved space
    rba_Reg_SRC_Srvreq_tst         VADCCG[2];
    volatile uint32 RESERVED18[52];                                  //[0xF0038AC0...0xF0038B8F] : reserved space
    rba_Reg_SRC_Dsadc_Srv_tst      DSADCSRM[6];
    volatile uint32 RESERVED19[8];                                   //[0xF0038BC0...0xF0038BDF] : reserved space
    rba_Reg_SRC_Eray_tst           ERAY;
    volatile uint32 RESERVED20[10];                                  //[0xF0038C08...0xF0038C2F] : reserved space
    volatile uint32 PMU[2];                                          //[0xF0038C30...0xF0038C34] : PMU 0 Service Request 0
    volatile uint32 RESERVED21[18];                                  //[0xF0038C38...0xF0038C7F] : reserved space
    volatile uint32 BMU;                                             //[0xF0038C80] : Bus Monitor Unit Service Request
    volatile uint32 RESERVED22[15];                                  //[0xF0038C84...0xF0038CBF] : reserved space
    volatile uint32 HSM[2];                                          //[0xF0038CC0...0xF0038CC4] : HSM Service Request 0
    volatile uint32 RESERVED23[2];                                   //[0xF0038CC8...0xF0038CCF] : reserved space
    volatile uint32 SCUDTS;                                          //[0xF0038CD0] : SCU DTS Busy Service Request
    volatile uint32 SCUERU[4];                                       //[0xF0038CD4...0xF0038CE0] : SCU ERU Service Request 0
    volatile uint32 RESERVED24[11];                                  //[0xF0038CE4...0xF0038D0F] : reserved space
    volatile uint32 SMU[3];                                          //[0xF0038D10...0xF0038D18] : SMU Service Request 0
    volatile uint32 RESERVED25[5];                                   //[0xF0038D1C...0xF0038D2F] : reserved space
    volatile uint32 PSI5[8];                                         //[0xF0038D30...0xF0038D4C] : PSI5 Service Request
    volatile uint32 RESERVED26[8];                                   //[0xF0038D50...0xF0038D6F] : reserved space
    volatile uint32 DAM[6];                                          //[0xF0038D70...0xF0038D84] : DAM Service Request 0
    volatile uint32 RESERVED27[6];                                   //[0xF0038D88...0xF0038D9F] : reserved space
    volatile uint32 CIFMI;                                           //[0xF0038DA0] : CIF MI Service Request
    volatile uint32 CIFMIEP;                                         //[0xF0038DA4] : CIF MI EP Service Request
    volatile uint32 CIFISP;                                          //[0xF0038DA8] : CIF ISP Service Request
    volatile uint32 CIFMJPEG;                                        //[0xF0038DAC] : CIF MJPEG Service Request
    volatile uint32 RESERVED28[12];                                  //[0xF0038DB0...0xF0038DDF] : reserved space
    volatile uint32 LMU;                                             //[0xF0038DE0] : LMU Service Request
    volatile uint32 RESERVED29[135];                                 //[0xF0038DE4...0xF0038FFF] : reserved space
    volatile uint32 GPSR00;                                          // [0xF0039000] : General Purpose Service Request 00
    volatile uint32 GPSR01;                                          // [0xF0039004] : General Purpose Service Request 01
    volatile uint32 GPSR02;                                          // [0xF0039008] : General Purpose Service Request 02
    volatile uint32 GPSR03;                                          // [0xF003900C] : General Purpose Service Request 03
    volatile uint32 RESERVED30[4];                                   // [0xF0039010...0xF003901F] : reserved space
    volatile uint32 GPSR10;                                          // [0xF0039020] : General Purpose Service Request 10
    volatile uint32 GPSR11;                                          // [0xF0039024] : General Purpose Service Request 11
    volatile uint32 GPSR12;                                          // [0xF0039028] : General Purpose Service Request 12
    volatile uint32 GPSR13;                                          // [0xF003902C] : General Purpose Service Request 13
    volatile uint32 RESERVED31[4];                                   // [0xF0039030...0xF003903F] : reserved space
    volatile uint32 GPSR20;                                          // [0xF0039040] : General Purpose Service Request 20
    volatile uint32 GPSR21;                                          // [0xF0039044] : General Purpose Service Request 21
    volatile uint32 GPSR22;                                          // [0xF0039048] : General Purpose Service Request 22
    volatile uint32 GPSR23;                                          // [0xF003904C] : General Purpose Service Request 23
    volatile uint32 RESERVED32[364];                                 //[0xF0039050...0xF00395FF] : reserved space
    rba_Reg_SRC_Gtm_tst            GTM;
} rba_Reg_SRC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SRC_tst SRC              RBA_REG_ATTR_MEM_BSS_SECTION;

/* Service Request Priority Number */
#define RBA_REG_SRC_SRPN_MSK          RBA_REG_SRC_UL(0x000000FF)
#define RBA_REG_SRC_SRPN_POS                                               RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_SRPN_LEN                                               RBA_REG_SRC_UL(8)

/* Service Request Node Enable Control */
#define RBA_REG_SRC_SRE_MSK          RBA_REG_SRC_UL(0x00000400)
#define RBA_REG_SRC_SRE_POS                                                RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_SRE_LEN                                                RBA_REG_SRC_UL(1)

/* Service Request Type of Service Control */
#define RBA_REG_SRC_TOS_MSK           RBA_REG_SRC_UL(0x00003800)
#define RBA_REG_SRC_TOS_POS                                                RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_TOS_LEN                                                RBA_REG_SRC_UL(3)

/* ECC */
#define RBA_REG_SRC_ECC_MSK            RBA_REG_SRC_UL(0x003F0000)
#define RBA_REG_SRC_ECC_POS                                                RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ECC_LEN                                                RBA_REG_SRC_UL(6)

/* Service Request Flag Bit Position */
#define RBA_REG_SRC_SRR_MSK              RBA_REG_SRC_UL(0x01000000)
#define RBA_REG_SRC_SRR_POS                                                RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_SRR_LEN                                                RBA_REG_SRC_UL(1)

/* Clear Service Request Flag */
#define RBA_REG_SRC_CLRR_MSK         RBA_REG_SRC_UL(0x02000000)
#define RBA_REG_SRC_CLRR_POS                                               RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CLRR_LEN                                               RBA_REG_SRC_UL(1)

/* Set Service Request Flag */
#define RBA_REG_SRC_SETR_MSK         RBA_REG_SRC_UL(0x04000000)
#define RBA_REG_SRC_SETR_POS                                               RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_SETR_LEN                                               RBA_REG_SRC_UL(1)

/* Interrupt Trigger Overflow Bit */
#define RBA_REG_SRC_IOV_MSK          RBA_REG_SRC_UL(0x08000000)
#define RBA_REG_SRC_IOV_POS                                                RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_IOV_LEN                                                RBA_REG_SRC_UL(1)

/* Interrupt Trigger Overflow Clear Bit */
#define RBA_REG_SRC_IOVCLR_MSK       RBA_REG_SRC_UL(0x10000000)
#define RBA_REG_SRC_IOVCLR_POS                                             RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_IOVCLR_LEN                                             RBA_REG_SRC_UL(1)

/* SW Sticky Bit */
#define RBA_REG_SRC_SWS_MSK          RBA_REG_SRC_UL(0x20000000)
#define RBA_REG_SRC_SWS_POS                                                RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_SWS_LEN                                                RBA_REG_SRC_UL(1)

/* SW Sticky Clear Bit */
#define RBA_REG_SRC_SWSCLR_MSK       RBA_REG_SRC_UL(0x40000000)
#define RBA_REG_SRC_SWSCLR_POS                                             RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_SWSCLR_LEN                                             RBA_REG_SRC_UL(1)

/* SW Sticky Clear Bit Position */
#define RBA_REG_SRC_BUSY_MSK            RBA_REG_SRC_UL(0x80000000)
#define RBA_REG_SRC_BUSY_POS                                               RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_BUSY_LEN                                               RBA_REG_SRC_UL(1)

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

/* RBA_REG_SRC_CPUxSBSRC_SRPN (rw) */
#define RBA_REG_SRC_CPUxSBSRC_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_CPUxSBSRC_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_CPUxSBSRC_SRE (rw) */
#define RBA_REG_SRC_CPUxSBSRC_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_CPUxSBSRC_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CPUxSBSRC_TOS (rw) */
#define RBA_REG_SRC_CPUxSBSRC_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_CPUxSBSRC_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_CPUxSBSRC_ECC (rwh) */
#define RBA_REG_SRC_CPUxSBSRC_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_CPUxSBSRC_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_CPUxSBSRC_SRR (rh) */
#define RBA_REG_SRC_CPUxSBSRC_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_CPUxSBSRC_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CPUxSBSRC_CLRR (w) */
#define RBA_REG_SRC_CPUxSBSRC_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CPUxSBSRC_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CPUxSBSRC_SETR (w) */
#define RBA_REG_SRC_CPUxSBSRC_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_CPUxSBSRC_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CPUxSBSRC_IOV (rh) */
#define RBA_REG_SRC_CPUxSBSRC_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_CPUxSBSRC_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CPUxSBSRC_IOVCLR (w) */
#define RBA_REG_SRC_CPUxSBSRC_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_CPUxSBSRC_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CPUxSBSRC_SWS (rh) */
#define RBA_REG_SRC_CPUxSBSRC_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_CPUxSBSRC_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CPUxSBSRC_SWSCLR (w) */
#define RBA_REG_SRC_CPUxSBSRC_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_CPUxSBSRC_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CPUxSBSRC_BUSY (rh) */
#define RBA_REG_SRC_CPUxSBSRC_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_CPUxSBSRC_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_EMEM_SRPN (rw) */
#define RBA_REG_SRC_EMEM_SRPN_POS                                          RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_EMEM_SRPN_LEN                                          RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_EMEM_SRE (rw) */
#define RBA_REG_SRC_EMEM_SRE_POS                                           RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_EMEM_SRE_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_EMEM_TOS (rw) */
#define RBA_REG_SRC_EMEM_TOS_POS                                           RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_EMEM_TOS_LEN                                           RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_EMEM_ECC (rwh) */
#define RBA_REG_SRC_EMEM_ECC_POS                                           RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_EMEM_ECC_LEN                                           RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_EMEM_SRR (rh) */
#define RBA_REG_SRC_EMEM_SRR_POS                                           RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_EMEM_SRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_EMEM_CLRR (w) */
#define RBA_REG_SRC_EMEM_CLRR_POS                                          RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_EMEM_CLRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_EMEM_SETR (w) */
#define RBA_REG_SRC_EMEM_SETR_POS                                          RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_EMEM_SETR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_EMEM_IOV (rh) */
#define RBA_REG_SRC_EMEM_IOV_POS                                           RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_EMEM_IOV_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_EMEM_IOVCLR (w) */
#define RBA_REG_SRC_EMEM_IOVCLR_POS                                        RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_EMEM_IOVCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_EMEM_SWS (rh) */
#define RBA_REG_SRC_EMEM_SWS_POS                                           RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_EMEM_SWS_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_EMEM_SWSCLR (w) */
#define RBA_REG_SRC_EMEM_SWSCLR_POS                                        RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_EMEM_SWSCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_EMEM_BUSY (rh) */
#define RBA_REG_SRC_EMEM_BUSY_POS                                          RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_EMEM_BUSY_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_AGBT_SRPN (rw) */
#define RBA_REG_SRC_AGBT_SRPN_POS                                          RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_AGBT_SRPN_LEN                                          RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_AGBT_SRE (rw) */
#define RBA_REG_SRC_AGBT_SRE_POS                                           RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_AGBT_SRE_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_AGBT_TOS (rw) */
#define RBA_REG_SRC_AGBT_TOS_POS                                           RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_AGBT_TOS_LEN                                           RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_AGBT_ECC (rwh) */
#define RBA_REG_SRC_AGBT_ECC_POS                                           RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_AGBT_ECC_LEN                                           RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_AGBT_SRR (rh) */
#define RBA_REG_SRC_AGBT_SRR_POS                                           RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_AGBT_SRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_AGBT_CLRR (w) */
#define RBA_REG_SRC_AGBT_CLRR_POS                                          RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_AGBT_CLRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_AGBT_SETR (w) */
#define RBA_REG_SRC_AGBT_SETR_POS                                          RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_AGBT_SETR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_AGBT_IOV (rh) */
#define RBA_REG_SRC_AGBT_IOV_POS                                           RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_AGBT_IOV_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_AGBT_IOVCLR (w) */
#define RBA_REG_SRC_AGBT_IOVCLR_POS                                        RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_AGBT_IOVCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_AGBT_SWS (rh) */
#define RBA_REG_SRC_AGBT_SWS_POS                                           RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_AGBT_SWS_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_AGBT_SWSCLR (w) */
#define RBA_REG_SRC_AGBT_SWSCLR_POS                                        RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_AGBT_SWSCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_AGBT_BUSY (rh) */
#define RBA_REG_SRC_AGBT_BUSY_POS                                          RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_AGBT_BUSY_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BCUSPBSBSRC_SRPN (rw) */
#define RBA_REG_SRC_BCUSPBSBSRC_SRPN_POS                                   RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_BCUSPBSBSRC_SRPN_LEN                                   RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_BCUSPBSBSRC_SRE (rw) */
#define RBA_REG_SRC_BCUSPBSBSRC_SRE_POS                                    RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_BCUSPBSBSRC_SRE_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BCUSPBSBSRC_TOS (rw) */
#define RBA_REG_SRC_BCUSPBSBSRC_TOS_POS                                    RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_BCUSPBSBSRC_TOS_LEN                                    RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_BCUSPBSBSRC_ECC (rwh) */
#define RBA_REG_SRC_BCUSPBSBSRC_ECC_POS                                    RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_BCUSPBSBSRC_ECC_LEN                                    RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_BCUSPBSBSRC_SRR (rh) */
#define RBA_REG_SRC_BCUSPBSBSRC_SRR_POS                                    RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_BCUSPBSBSRC_SRR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BCUSPBSBSRC_CLRR (w) */
#define RBA_REG_SRC_BCUSPBSBSRC_CLRR_POS                                   RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_BCUSPBSBSRC_CLRR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BCUSPBSBSRC_SETR (w) */
#define RBA_REG_SRC_BCUSPBSBSRC_SETR_POS                                   RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_BCUSPBSBSRC_SETR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BCUSPBSBSRC_IOV (rh) */
#define RBA_REG_SRC_BCUSPBSBSRC_IOV_POS                                    RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_BCUSPBSBSRC_IOV_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BCUSPBSBSRC_IOVCLR (w) */
#define RBA_REG_SRC_BCUSPBSBSRC_IOVCLR_POS                                 RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_BCUSPBSBSRC_IOVCLR_LEN                                 RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BCUSPBSBSRC_SWS (rh) */
#define RBA_REG_SRC_BCUSPBSBSRC_SWS_POS                                    RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_BCUSPBSBSRC_SWS_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BCUSPBSBSRC_SWSCLR (w) */
#define RBA_REG_SRC_BCUSPBSBSRC_SWSCLR_POS                                 RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_BCUSPBSBSRC_SWSCLR_LEN                                 RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BCUSPBSBSRC_BUSY (rh) */
#define RBA_REG_SRC_BCUSPBSBSRC_BUSY_POS                                   RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_BCUSPBSBSRC_BUSY_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_XBARSRC_SRPN (rw) */
#define RBA_REG_SRC_XBARSRC_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_XBARSRC_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_XBARSRC_SRE (rw) */
#define RBA_REG_SRC_XBARSRC_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_XBARSRC_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_XBARSRC_TOS (rw) */
#define RBA_REG_SRC_XBARSRC_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_XBARSRC_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_XBARSRC_ECC (rwh) */
#define RBA_REG_SRC_XBARSRC_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_XBARSRC_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_XBARSRC_SRR (rh) */
#define RBA_REG_SRC_XBARSRC_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_XBARSRC_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_XBARSRC_CLRR (w) */
#define RBA_REG_SRC_XBARSRC_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_XBARSRC_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_XBARSRC_SETR (w) */
#define RBA_REG_SRC_XBARSRC_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_XBARSRC_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_XBARSRC_IOV (rh) */
#define RBA_REG_SRC_XBARSRC_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_XBARSRC_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_XBARSRC_IOVCLR (w) */
#define RBA_REG_SRC_XBARSRC_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_XBARSRC_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_XBARSRC_SWS (rh) */
#define RBA_REG_SRC_XBARSRC_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_XBARSRC_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_XBARSRC_SWSCLR (w) */
#define RBA_REG_SRC_XBARSRC_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_XBARSRC_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_XBARSRC_BUSY (rh) */
#define RBA_REG_SRC_XBARSRC_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_XBARSRC_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CERBERUSx_SRPN (rw) */
#define RBA_REG_SRC_CERBERUSx_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_CERBERUSx_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_CERBERUSx_SRE (rw) */
#define RBA_REG_SRC_CERBERUSx_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_CERBERUSx_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CERBERUSx_TOS (rw) */
#define RBA_REG_SRC_CERBERUSx_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_CERBERUSx_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_CERBERUSx_ECC (rwh) */
#define RBA_REG_SRC_CERBERUSx_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_CERBERUSx_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_CERBERUSx_SRR (rh) */
#define RBA_REG_SRC_CERBERUSx_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_CERBERUSx_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CERBERUSx_CLRR (w) */
#define RBA_REG_SRC_CERBERUSx_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CERBERUSx_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CERBERUSx_SETR (w) */
#define RBA_REG_SRC_CERBERUSx_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_CERBERUSx_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CERBERUSx_IOV (rh) */
#define RBA_REG_SRC_CERBERUSx_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_CERBERUSx_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CERBERUSx_IOVCLR (w) */
#define RBA_REG_SRC_CERBERUSx_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_CERBERUSx_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CERBERUSx_SWS (rh) */
#define RBA_REG_SRC_CERBERUSx_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_CERBERUSx_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CERBERUSx_SWSCLR (w) */
#define RBA_REG_SRC_CERBERUSx_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_CERBERUSx_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CERBERUSx_BUSY (rh) */
#define RBA_REG_SRC_CERBERUSx_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_CERBERUSx_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxTX_SRPN (rw) */
#define RBA_REG_SRC_ASCLINxTX_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ASCLINxTX_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ASCLINxTX_SRE (rw) */
#define RBA_REG_SRC_ASCLINxTX_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ASCLINxTX_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxTX_TOS (rw) */
#define RBA_REG_SRC_ASCLINxTX_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ASCLINxTX_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ASCLINxTX_ECC (rwh) */
#define RBA_REG_SRC_ASCLINxTX_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ASCLINxTX_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ASCLINxTX_SRR (rh) */
#define RBA_REG_SRC_ASCLINxTX_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ASCLINxTX_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxTX_CLRR (w) */
#define RBA_REG_SRC_ASCLINxTX_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ASCLINxTX_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxTX_SETR (w) */
#define RBA_REG_SRC_ASCLINxTX_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ASCLINxTX_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxTX_IOV (rh) */
#define RBA_REG_SRC_ASCLINxTX_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ASCLINxTX_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxTX_IOVCLR (w) */
#define RBA_REG_SRC_ASCLINxTX_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ASCLINxTX_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxTX_SWS (rh) */
#define RBA_REG_SRC_ASCLINxTX_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ASCLINxTX_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxTX_SWSCLR (w) */
#define RBA_REG_SRC_ASCLINxTX_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ASCLINxTX_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxTX_BUSY (rh) */
#define RBA_REG_SRC_ASCLINxTX_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ASCLINxTX_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxRX_SRPN (rw) */
#define RBA_REG_SRC_ASCLINxRX_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ASCLINxRX_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ASCLINxRX_SRE (rw) */
#define RBA_REG_SRC_ASCLINxRX_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ASCLINxRX_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxRX_TOS (rw) */
#define RBA_REG_SRC_ASCLINxRX_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ASCLINxRX_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ASCLINxRX_ECC (rwh) */
#define RBA_REG_SRC_ASCLINxRX_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ASCLINxRX_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ASCLINxRX_SRR (rh) */
#define RBA_REG_SRC_ASCLINxRX_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ASCLINxRX_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxRX_CLRR (w) */
#define RBA_REG_SRC_ASCLINxRX_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ASCLINxRX_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxRX_SETR (w) */
#define RBA_REG_SRC_ASCLINxRX_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ASCLINxRX_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxRX_IOV (rh) */
#define RBA_REG_SRC_ASCLINxRX_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ASCLINxRX_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxRX_IOVCLR (w) */
#define RBA_REG_SRC_ASCLINxRX_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ASCLINxRX_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxRX_SWS (rh) */
#define RBA_REG_SRC_ASCLINxRX_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ASCLINxRX_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxRX_SWSCLR (w) */
#define RBA_REG_SRC_ASCLINxRX_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ASCLINxRX_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxRX_BUSY (rh) */
#define RBA_REG_SRC_ASCLINxRX_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ASCLINxRX_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxERR_SRPN (rw) */
#define RBA_REG_SRC_ASCLINxERR_SRPN_POS                                    RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ASCLINxERR_SRPN_LEN                                    RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ASCLINxERR_SRE (rw) */
#define RBA_REG_SRC_ASCLINxERR_SRE_POS                                     RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ASCLINxERR_SRE_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxERR_TOS (rw) */
#define RBA_REG_SRC_ASCLINxERR_TOS_POS                                     RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ASCLINxERR_TOS_LEN                                     RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ASCLINxERR_ECC (rwh) */
#define RBA_REG_SRC_ASCLINxERR_ECC_POS                                     RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ASCLINxERR_ECC_LEN                                     RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ASCLINxERR_SRR (rh) */
#define RBA_REG_SRC_ASCLINxERR_SRR_POS                                     RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ASCLINxERR_SRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxERR_CLRR (w) */
#define RBA_REG_SRC_ASCLINxERR_CLRR_POS                                    RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ASCLINxERR_CLRR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxERR_SETR (w) */
#define RBA_REG_SRC_ASCLINxERR_SETR_POS                                    RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ASCLINxERR_SETR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxERR_IOV (rh) */
#define RBA_REG_SRC_ASCLINxERR_IOV_POS                                     RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ASCLINxERR_IOV_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxERR_IOVCLR (w) */
#define RBA_REG_SRC_ASCLINxERR_IOVCLR_POS                                  RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ASCLINxERR_IOVCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxERR_SWS (rh) */
#define RBA_REG_SRC_ASCLINxERR_SWS_POS                                     RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ASCLINxERR_SWS_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxERR_SWSCLR (w) */
#define RBA_REG_SRC_ASCLINxERR_SWSCLR_POS                                  RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ASCLINxERR_SWSCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ASCLINxERR_BUSY (rh) */
#define RBA_REG_SRC_ASCLINxERR_BUSY_POS                                    RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ASCLINxERR_BUSY_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxTX_SRPN (rw) */
#define RBA_REG_SRC_QSPIxTX_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_QSPIxTX_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_QSPIxTX_SRE (rw) */
#define RBA_REG_SRC_QSPIxTX_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_QSPIxTX_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxTX_TOS (rw) */
#define RBA_REG_SRC_QSPIxTX_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_QSPIxTX_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_QSPIxTX_ECC (rwh) */
#define RBA_REG_SRC_QSPIxTX_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_QSPIxTX_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_QSPIxTX_SRR (rh) */
#define RBA_REG_SRC_QSPIxTX_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_QSPIxTX_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxTX_CLRR (w) */
#define RBA_REG_SRC_QSPIxTX_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_QSPIxTX_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxTX_SETR (w) */
#define RBA_REG_SRC_QSPIxTX_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_QSPIxTX_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxTX_IOV (rh) */
#define RBA_REG_SRC_QSPIxTX_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_QSPIxTX_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxTX_IOVCLR (w) */
#define RBA_REG_SRC_QSPIxTX_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_QSPIxTX_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxTX_SWS (rh) */
#define RBA_REG_SRC_QSPIxTX_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_QSPIxTX_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxTX_SWSCLR (w) */
#define RBA_REG_SRC_QSPIxTX_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_QSPIxTX_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxTX_BUSY (rh) */
#define RBA_REG_SRC_QSPIxTX_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_QSPIxTX_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxRX_SRPN (rw) */
#define RBA_REG_SRC_QSPIxRX_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_QSPIxRX_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_QSPIxRX_SRE (rw) */
#define RBA_REG_SRC_QSPIxRX_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_QSPIxRX_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxRX_TOS (rw) */
#define RBA_REG_SRC_QSPIxRX_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_QSPIxRX_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_QSPIxRX_ECC (rwh) */
#define RBA_REG_SRC_QSPIxRX_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_QSPIxRX_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_QSPIxRX_SRR (rh) */
#define RBA_REG_SRC_QSPIxRX_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_QSPIxRX_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxRX_CLRR (w) */
#define RBA_REG_SRC_QSPIxRX_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_QSPIxRX_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxRX_SETR (w) */
#define RBA_REG_SRC_QSPIxRX_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_QSPIxRX_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxRX_IOV (rh) */
#define RBA_REG_SRC_QSPIxRX_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_QSPIxRX_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxRX_IOVCLR (w) */
#define RBA_REG_SRC_QSPIxRX_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_QSPIxRX_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxRX_SWS (rh) */
#define RBA_REG_SRC_QSPIxRX_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_QSPIxRX_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxRX_SWSCLR (w) */
#define RBA_REG_SRC_QSPIxRX_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_QSPIxRX_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxRX_BUSY (rh) */
#define RBA_REG_SRC_QSPIxRX_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_QSPIxRX_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxERR_SRPN (rw) */
#define RBA_REG_SRC_QSPIxERR_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_QSPIxERR_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_QSPIxERR_SRE (rw) */
#define RBA_REG_SRC_QSPIxERR_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_QSPIxERR_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxERR_TOS (rw) */
#define RBA_REG_SRC_QSPIxERR_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_QSPIxERR_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_QSPIxERR_ECC (rwh) */
#define RBA_REG_SRC_QSPIxERR_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_QSPIxERR_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_QSPIxERR_SRR (rh) */
#define RBA_REG_SRC_QSPIxERR_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_QSPIxERR_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxERR_CLRR (w) */
#define RBA_REG_SRC_QSPIxERR_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_QSPIxERR_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxERR_SETR (w) */
#define RBA_REG_SRC_QSPIxERR_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_QSPIxERR_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxERR_IOV (rh) */
#define RBA_REG_SRC_QSPIxERR_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_QSPIxERR_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxERR_IOVCLR (w) */
#define RBA_REG_SRC_QSPIxERR_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_QSPIxERR_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxERR_SWS (rh) */
#define RBA_REG_SRC_QSPIxERR_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_QSPIxERR_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxERR_SWSCLR (w) */
#define RBA_REG_SRC_QSPIxERR_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_QSPIxERR_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxERR_BUSY (rh) */
#define RBA_REG_SRC_QSPIxERR_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_QSPIxERR_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxPT_SRPN (rw) */
#define RBA_REG_SRC_QSPIxPT_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_QSPIxPT_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_QSPIxPT_SRE (rw) */
#define RBA_REG_SRC_QSPIxPT_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_QSPIxPT_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxPT_TOS (rw) */
#define RBA_REG_SRC_QSPIxPT_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_QSPIxPT_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_QSPIxPT_ECC (rwh) */
#define RBA_REG_SRC_QSPIxPT_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_QSPIxPT_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_QSPIxPT_SRR (rh) */
#define RBA_REG_SRC_QSPIxPT_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_QSPIxPT_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxPT_CLRR (w) */
#define RBA_REG_SRC_QSPIxPT_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_QSPIxPT_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxPT_SETR (w) */
#define RBA_REG_SRC_QSPIxPT_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_QSPIxPT_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxPT_IOV (rh) */
#define RBA_REG_SRC_QSPIxPT_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_QSPIxPT_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxPT_IOVCLR (w) */
#define RBA_REG_SRC_QSPIxPT_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_QSPIxPT_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxPT_SWS (rh) */
#define RBA_REG_SRC_QSPIxPT_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_QSPIxPT_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxPT_SWSCLR (w) */
#define RBA_REG_SRC_QSPIxPT_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_QSPIxPT_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxPT_BUSY (rh) */
#define RBA_REG_SRC_QSPIxPT_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_QSPIxPT_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxHC_SRPN (rw) */
#define RBA_REG_SRC_QSPIxHC_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_QSPIxHC_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_QSPIxHC_SRE (rw) */
#define RBA_REG_SRC_QSPIxHC_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_QSPIxHC_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxHC_TOS (rw) */
#define RBA_REG_SRC_QSPIxHC_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_QSPIxHC_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_QSPIxHC_ECC (rwh) */
#define RBA_REG_SRC_QSPIxHC_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_QSPIxHC_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_QSPIxHC_SRR (rh) */
#define RBA_REG_SRC_QSPIxHC_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_QSPIxHC_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxHC_CLRR (w) */
#define RBA_REG_SRC_QSPIxHC_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_QSPIxHC_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxHC_SETR (w) */
#define RBA_REG_SRC_QSPIxHC_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_QSPIxHC_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxHC_IOV (rh) */
#define RBA_REG_SRC_QSPIxHC_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_QSPIxHC_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxHC_IOVCLR (w) */
#define RBA_REG_SRC_QSPIxHC_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_QSPIxHC_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxHC_SWS (rh) */
#define RBA_REG_SRC_QSPIxHC_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_QSPIxHC_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxHC_SWSCLR (w) */
#define RBA_REG_SRC_QSPIxHC_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_QSPIxHC_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxHC_BUSY (rh) */
#define RBA_REG_SRC_QSPIxHC_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_QSPIxHC_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxU_SRPN (rw) */
#define RBA_REG_SRC_QSPIxU_SRPN_POS                                        RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_QSPIxU_SRPN_LEN                                        RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_QSPIxU_SRE (rw) */
#define RBA_REG_SRC_QSPIxU_SRE_POS                                         RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_QSPIxU_SRE_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxU_TOS (rw) */
#define RBA_REG_SRC_QSPIxU_TOS_POS                                         RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_QSPIxU_TOS_LEN                                         RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_QSPIxU_ECC (rwh) */
#define RBA_REG_SRC_QSPIxU_ECC_POS                                         RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_QSPIxU_ECC_LEN                                         RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_QSPIxU_SRR (rh) */
#define RBA_REG_SRC_QSPIxU_SRR_POS                                         RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_QSPIxU_SRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxU_CLRR (w) */
#define RBA_REG_SRC_QSPIxU_CLRR_POS                                        RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_QSPIxU_CLRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxU_SETR (w) */
#define RBA_REG_SRC_QSPIxU_SETR_POS                                        RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_QSPIxU_SETR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxU_IOV (rh) */
#define RBA_REG_SRC_QSPIxU_IOV_POS                                         RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_QSPIxU_IOV_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxU_IOVCLR (w) */
#define RBA_REG_SRC_QSPIxU_IOVCLR_POS                                      RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_QSPIxU_IOVCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxU_SWS (rh) */
#define RBA_REG_SRC_QSPIxU_SWS_POS                                         RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_QSPIxU_SWS_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxU_SWSCLR (w) */
#define RBA_REG_SRC_QSPIxU_SWSCLR_POS                                      RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_QSPIxU_SWSCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_QSPIxU_BUSY (rh) */
#define RBA_REG_SRC_QSPIxU_BUSY_POS                                        RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_QSPIxU_BUSY_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSCT_SRPN (rw) */
#define RBA_REG_SRC_HSCT_SRPN_POS                                          RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_HSCT_SRPN_LEN                                          RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_HSCT_SRE (rw) */
#define RBA_REG_SRC_HSCT_SRE_POS                                           RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_HSCT_SRE_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSCT_TOS (rw) */
#define RBA_REG_SRC_HSCT_TOS_POS                                           RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_HSCT_TOS_LEN                                           RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_HSCT_ECC (rwh) */
#define RBA_REG_SRC_HSCT_ECC_POS                                           RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_HSCT_ECC_LEN                                           RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_HSCT_SRR (rh) */
#define RBA_REG_SRC_HSCT_SRR_POS                                           RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_HSCT_SRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSCT_CLRR (w) */
#define RBA_REG_SRC_HSCT_CLRR_POS                                          RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_HSCT_CLRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSCT_SETR (w) */
#define RBA_REG_SRC_HSCT_SETR_POS                                          RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_HSCT_SETR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSCT_IOV (rh) */
#define RBA_REG_SRC_HSCT_IOV_POS                                           RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_HSCT_IOV_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSCT_IOVCLR (w) */
#define RBA_REG_SRC_HSCT_IOVCLR_POS                                        RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_HSCT_IOVCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSCT_SWS (rh) */
#define RBA_REG_SRC_HSCT_SWS_POS                                           RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_HSCT_SWS_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSCT_SWSCLR (w) */
#define RBA_REG_SRC_HSCT_SWSCLR_POS                                        RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_HSCT_SWSCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSCT_BUSY (rh) */
#define RBA_REG_SRC_HSCT_BUSY_POS                                          RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_HSCT_BUSY_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLCOKx_SRPN (rw) */
#define RBA_REG_SRC_HSSLCOKx_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_HSSLCOKx_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_HSSLCOKx_SRE (rw) */
#define RBA_REG_SRC_HSSLCOKx_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_HSSLCOKx_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLCOKx_TOS (rw) */
#define RBA_REG_SRC_HSSLCOKx_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_HSSLCOKx_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_HSSLCOKx_ECC (rwh) */
#define RBA_REG_SRC_HSSLCOKx_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_HSSLCOKx_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_HSSLCOKx_SRR (rh) */
#define RBA_REG_SRC_HSSLCOKx_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_HSSLCOKx_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLCOKx_CLRR (w) */
#define RBA_REG_SRC_HSSLCOKx_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_HSSLCOKx_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLCOKx_SETR (w) */
#define RBA_REG_SRC_HSSLCOKx_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_HSSLCOKx_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLCOKx_IOV (rh) */
#define RBA_REG_SRC_HSSLCOKx_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_HSSLCOKx_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLCOKx_IOVCLR (w) */
#define RBA_REG_SRC_HSSLCOKx_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_HSSLCOKx_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLCOKx_SWS (rh) */
#define RBA_REG_SRC_HSSLCOKx_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_HSSLCOKx_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLCOKx_SWSCLR (w) */
#define RBA_REG_SRC_HSSLCOKx_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_HSSLCOKx_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLCOKx_BUSY (rh) */
#define RBA_REG_SRC_HSSLCOKx_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_HSSLCOKx_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLRDIx_SRPN (rw) */
#define RBA_REG_SRC_HSSLRDIx_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_HSSLRDIx_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_HSSLRDIx_SRE (rw) */
#define RBA_REG_SRC_HSSLRDIx_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_HSSLRDIx_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLRDIx_TOS (rw) */
#define RBA_REG_SRC_HSSLRDIx_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_HSSLRDIx_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_HSSLRDIx_ECC (rwh) */
#define RBA_REG_SRC_HSSLRDIx_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_HSSLRDIx_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_HSSLRDIx_SRR (rh) */
#define RBA_REG_SRC_HSSLRDIx_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_HSSLRDIx_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLRDIx_CLRR (w) */
#define RBA_REG_SRC_HSSLRDIx_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_HSSLRDIx_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLRDIx_SETR (w) */
#define RBA_REG_SRC_HSSLRDIx_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_HSSLRDIx_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLRDIx_IOV (rh) */
#define RBA_REG_SRC_HSSLRDIx_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_HSSLRDIx_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLRDIx_IOVCLR (w) */
#define RBA_REG_SRC_HSSLRDIx_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_HSSLRDIx_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLRDIx_SWS (rh) */
#define RBA_REG_SRC_HSSLRDIx_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_HSSLRDIx_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLRDIx_SWSCLR (w) */
#define RBA_REG_SRC_HSSLRDIx_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_HSSLRDIx_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLRDIx_BUSY (rh) */
#define RBA_REG_SRC_HSSLRDIx_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_HSSLRDIx_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLERRx_SRPN (rw) */
#define RBA_REG_SRC_HSSLERRx_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_HSSLERRx_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_HSSLERRx_SRE (rw) */
#define RBA_REG_SRC_HSSLERRx_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_HSSLERRx_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLERRx_TOS (rw) */
#define RBA_REG_SRC_HSSLERRx_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_HSSLERRx_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_HSSLERRx_ECC (rwh) */
#define RBA_REG_SRC_HSSLERRx_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_HSSLERRx_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_HSSLERRx_SRR (rh) */
#define RBA_REG_SRC_HSSLERRx_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_HSSLERRx_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLERRx_CLRR (w) */
#define RBA_REG_SRC_HSSLERRx_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_HSSLERRx_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLERRx_SETR (w) */
#define RBA_REG_SRC_HSSLERRx_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_HSSLERRx_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLERRx_IOV (rh) */
#define RBA_REG_SRC_HSSLERRx_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_HSSLERRx_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLERRx_IOVCLR (w) */
#define RBA_REG_SRC_HSSLERRx_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_HSSLERRx_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLERRx_SWS (rh) */
#define RBA_REG_SRC_HSSLERRx_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_HSSLERRx_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLERRx_SWSCLR (w) */
#define RBA_REG_SRC_HSSLERRx_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_HSSLERRx_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLERRx_BUSY (rh) */
#define RBA_REG_SRC_HSSLERRx_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_HSSLERRx_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLTRGx_SRPN (rw) */
#define RBA_REG_SRC_HSSLTRGx_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_HSSLTRGx_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_HSSLTRGx_SRE (rw) */
#define RBA_REG_SRC_HSSLTRGx_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_HSSLTRGx_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLTRGx_TOS (rw) */
#define RBA_REG_SRC_HSSLTRGx_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_HSSLTRGx_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_HSSLTRGx_ECC (rwh) */
#define RBA_REG_SRC_HSSLTRGx_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_HSSLTRGx_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_HSSLTRGx_SRR (rh) */
#define RBA_REG_SRC_HSSLTRGx_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_HSSLTRGx_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLTRGx_CLRR (w) */
#define RBA_REG_SRC_HSSLTRGx_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_HSSLTRGx_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLTRGx_SETR (w) */
#define RBA_REG_SRC_HSSLTRGx_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_HSSLTRGx_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLTRGx_IOV (rh) */
#define RBA_REG_SRC_HSSLTRGx_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_HSSLTRGx_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLTRGx_IOVCLR (w) */
#define RBA_REG_SRC_HSSLTRGx_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_HSSLTRGx_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLTRGx_SWS (rh) */
#define RBA_REG_SRC_HSSLTRGx_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_HSSLTRGx_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLTRGx_SWSCLR (w) */
#define RBA_REG_SRC_HSSLTRGx_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_HSSLTRGx_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLTRGx_BUSY (rh) */
#define RBA_REG_SRC_HSSLTRGx_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_HSSLTRGx_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLEXI_SRPN (rw) */
#define RBA_REG_SRC_HSSLEXI_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_HSSLEXI_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_HSSLEXI_SRE (rw) */
#define RBA_REG_SRC_HSSLEXI_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_HSSLEXI_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLEXI_TOS (rw) */
#define RBA_REG_SRC_HSSLEXI_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_HSSLEXI_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_HSSLEXI_ECC (rwh) */
#define RBA_REG_SRC_HSSLEXI_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_HSSLEXI_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_HSSLEXI_SRR (rh) */
#define RBA_REG_SRC_HSSLEXI_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_HSSLEXI_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLEXI_CLRR (w) */
#define RBA_REG_SRC_HSSLEXI_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_HSSLEXI_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLEXI_SETR (w) */
#define RBA_REG_SRC_HSSLEXI_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_HSSLEXI_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLEXI_IOV (rh) */
#define RBA_REG_SRC_HSSLEXI_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_HSSLEXI_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLEXI_IOVCLR (w) */
#define RBA_REG_SRC_HSSLEXI_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_HSSLEXI_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLEXI_SWS (rh) */
#define RBA_REG_SRC_HSSLEXI_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_HSSLEXI_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLEXI_SWSCLR (w) */
#define RBA_REG_SRC_HSSLEXI_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_HSSLEXI_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSSLEXI_BUSY (rh) */
#define RBA_REG_SRC_HSSLEXI_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_HSSLEXI_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0BREQ_SRPN (rw) */
#define RBA_REG_SRC_I2C0BREQ_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_I2C0BREQ_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_I2C0BREQ_SRE (rw) */
#define RBA_REG_SRC_I2C0BREQ_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_I2C0BREQ_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0BREQ_TOS (rw) */
#define RBA_REG_SRC_I2C0BREQ_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_I2C0BREQ_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_I2C0BREQ_ECC (rwh) */
#define RBA_REG_SRC_I2C0BREQ_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_I2C0BREQ_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_I2C0BREQ_SRR (rh) */
#define RBA_REG_SRC_I2C0BREQ_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_I2C0BREQ_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0BREQ_CLRR (w) */
#define RBA_REG_SRC_I2C0BREQ_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_I2C0BREQ_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0BREQ_SETR (w) */
#define RBA_REG_SRC_I2C0BREQ_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_I2C0BREQ_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0BREQ_IOV (rh) */
#define RBA_REG_SRC_I2C0BREQ_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_I2C0BREQ_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0BREQ_IOVCLR (w) */
#define RBA_REG_SRC_I2C0BREQ_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_I2C0BREQ_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0BREQ_SWS (rh) */
#define RBA_REG_SRC_I2C0BREQ_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_I2C0BREQ_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0BREQ_SWSCLR (w) */
#define RBA_REG_SRC_I2C0BREQ_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_I2C0BREQ_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0BREQ_BUSY (rh) */
#define RBA_REG_SRC_I2C0BREQ_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_I2C0BREQ_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LBREQ_SRPN (rw) */
#define RBA_REG_SRC_I2C0LBREQ_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_I2C0LBREQ_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_I2C0LBREQ_SRE (rw) */
#define RBA_REG_SRC_I2C0LBREQ_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_I2C0LBREQ_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LBREQ_TOS (rw) */
#define RBA_REG_SRC_I2C0LBREQ_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_I2C0LBREQ_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_I2C0LBREQ_ECC (rwh) */
#define RBA_REG_SRC_I2C0LBREQ_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_I2C0LBREQ_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_I2C0LBREQ_SRR (rh) */
#define RBA_REG_SRC_I2C0LBREQ_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_I2C0LBREQ_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LBREQ_CLRR (w) */
#define RBA_REG_SRC_I2C0LBREQ_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_I2C0LBREQ_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LBREQ_SETR (w) */
#define RBA_REG_SRC_I2C0LBREQ_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_I2C0LBREQ_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LBREQ_IOV (rh) */
#define RBA_REG_SRC_I2C0LBREQ_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_I2C0LBREQ_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LBREQ_IOVCLR (w) */
#define RBA_REG_SRC_I2C0LBREQ_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_I2C0LBREQ_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LBREQ_SWS (rh) */
#define RBA_REG_SRC_I2C0LBREQ_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_I2C0LBREQ_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LBREQ_SWSCLR (w) */
#define RBA_REG_SRC_I2C0LBREQ_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_I2C0LBREQ_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LBREQ_BUSY (rh) */
#define RBA_REG_SRC_I2C0LBREQ_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_I2C0LBREQ_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0SREQ_SRPN (rw) */
#define RBA_REG_SRC_I2C0SREQ_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_I2C0SREQ_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_I2C0SREQ_SRE (rw) */
#define RBA_REG_SRC_I2C0SREQ_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_I2C0SREQ_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0SREQ_TOS (rw) */
#define RBA_REG_SRC_I2C0SREQ_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_I2C0SREQ_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_I2C0SREQ_ECC (rwh) */
#define RBA_REG_SRC_I2C0SREQ_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_I2C0SREQ_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_I2C0SREQ_SRR (rh) */
#define RBA_REG_SRC_I2C0SREQ_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_I2C0SREQ_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0SREQ_CLRR (w) */
#define RBA_REG_SRC_I2C0SREQ_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_I2C0SREQ_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0SREQ_SETR (w) */
#define RBA_REG_SRC_I2C0SREQ_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_I2C0SREQ_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0SREQ_IOV (rh) */
#define RBA_REG_SRC_I2C0SREQ_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_I2C0SREQ_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0SREQ_IOVCLR (w) */
#define RBA_REG_SRC_I2C0SREQ_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_I2C0SREQ_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0SREQ_SWS (rh) */
#define RBA_REG_SRC_I2C0SREQ_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_I2C0SREQ_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0SREQ_SWSCLR (w) */
#define RBA_REG_SRC_I2C0SREQ_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_I2C0SREQ_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0SREQ_BUSY (rh) */
#define RBA_REG_SRC_I2C0SREQ_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_I2C0SREQ_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LSREQ_SRPN (rw) */
#define RBA_REG_SRC_I2C0LSREQ_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_I2C0LSREQ_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_I2C0LSREQ_SRE (rw) */
#define RBA_REG_SRC_I2C0LSREQ_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_I2C0LSREQ_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LSREQ_TOS (rw) */
#define RBA_REG_SRC_I2C0LSREQ_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_I2C0LSREQ_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_I2C0LSREQ_ECC (rwh) */
#define RBA_REG_SRC_I2C0LSREQ_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_I2C0LSREQ_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_I2C0LSREQ_SRR (rh) */
#define RBA_REG_SRC_I2C0LSREQ_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_I2C0LSREQ_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LSREQ_CLRR (w) */
#define RBA_REG_SRC_I2C0LSREQ_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_I2C0LSREQ_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LSREQ_SETR (w) */
#define RBA_REG_SRC_I2C0LSREQ_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_I2C0LSREQ_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LSREQ_IOV (rh) */
#define RBA_REG_SRC_I2C0LSREQ_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_I2C0LSREQ_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LSREQ_IOVCLR (w) */
#define RBA_REG_SRC_I2C0LSREQ_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_I2C0LSREQ_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LSREQ_SWS (rh) */
#define RBA_REG_SRC_I2C0LSREQ_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_I2C0LSREQ_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LSREQ_SWSCLR (w) */
#define RBA_REG_SRC_I2C0LSREQ_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_I2C0LSREQ_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0LSREQ_BUSY (rh) */
#define RBA_REG_SRC_I2C0LSREQ_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_I2C0LSREQ_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0ERR_SRPN (rw) */
#define RBA_REG_SRC_I2C0ERR_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_I2C0ERR_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_I2C0ERR_SRE (rw) */
#define RBA_REG_SRC_I2C0ERR_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_I2C0ERR_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0ERR_TOS (rw) */
#define RBA_REG_SRC_I2C0ERR_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_I2C0ERR_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_I2C0ERR_ECC (rwh) */
#define RBA_REG_SRC_I2C0ERR_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_I2C0ERR_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_I2C0ERR_SRR (rh) */
#define RBA_REG_SRC_I2C0ERR_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_I2C0ERR_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0ERR_CLRR (w) */
#define RBA_REG_SRC_I2C0ERR_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_I2C0ERR_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0ERR_SETR (w) */
#define RBA_REG_SRC_I2C0ERR_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_I2C0ERR_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0ERR_IOV (rh) */
#define RBA_REG_SRC_I2C0ERR_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_I2C0ERR_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0ERR_IOVCLR (w) */
#define RBA_REG_SRC_I2C0ERR_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_I2C0ERR_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0ERR_SWS (rh) */
#define RBA_REG_SRC_I2C0ERR_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_I2C0ERR_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0ERR_SWSCLR (w) */
#define RBA_REG_SRC_I2C0ERR_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_I2C0ERR_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0ERR_BUSY (rh) */
#define RBA_REG_SRC_I2C0ERR_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_I2C0ERR_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0P_SRPN (rw) */
#define RBA_REG_SRC_I2C0P_SRPN_POS                                         RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_I2C0P_SRPN_LEN                                         RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_I2C0P_SRE (rw) */
#define RBA_REG_SRC_I2C0P_SRE_POS                                          RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_I2C0P_SRE_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0P_TOS (rw) */
#define RBA_REG_SRC_I2C0P_TOS_POS                                          RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_I2C0P_TOS_LEN                                          RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_I2C0P_ECC (rwh) */
#define RBA_REG_SRC_I2C0P_ECC_POS                                          RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_I2C0P_ECC_LEN                                          RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_I2C0P_SRR (rh) */
#define RBA_REG_SRC_I2C0P_SRR_POS                                          RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_I2C0P_SRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0P_CLRR (w) */
#define RBA_REG_SRC_I2C0P_CLRR_POS                                         RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_I2C0P_CLRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0P_SETR (w) */
#define RBA_REG_SRC_I2C0P_SETR_POS                                         RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_I2C0P_SETR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0P_IOV (rh) */
#define RBA_REG_SRC_I2C0P_IOV_POS                                          RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_I2C0P_IOV_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0P_IOVCLR (w) */
#define RBA_REG_SRC_I2C0P_IOVCLR_POS                                       RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_I2C0P_IOVCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0P_SWS (rh) */
#define RBA_REG_SRC_I2C0P_SWS_POS                                          RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_I2C0P_SWS_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0P_SWSCLR (w) */
#define RBA_REG_SRC_I2C0P_SWSCLR_POS                                       RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_I2C0P_SWSCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_I2C0P_BUSY (rh) */
#define RBA_REG_SRC_I2C0P_BUSY_POS                                         RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_I2C0P_BUSY_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SENTx_SRPN (rw) */
#define RBA_REG_SRC_SENTx_SRPN_POS                                         RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_SENTx_SRPN_LEN                                         RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_SENTx_SRE (rw) */
#define RBA_REG_SRC_SENTx_SRE_POS                                          RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_SENTx_SRE_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SENTx_TOS (rw) */
#define RBA_REG_SRC_SENTx_TOS_POS                                          RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_SENTx_TOS_LEN                                          RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_SENTx_ECC (rwh) */
#define RBA_REG_SRC_SENTx_ECC_POS                                          RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_SENTx_ECC_LEN                                          RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_SENTx_SRR (rh) */
#define RBA_REG_SRC_SENTx_SRR_POS                                          RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_SENTx_SRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SENTx_CLRR (w) */
#define RBA_REG_SRC_SENTx_CLRR_POS                                         RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_SENTx_CLRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SENTx_SETR (w) */
#define RBA_REG_SRC_SENTx_SETR_POS                                         RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_SENTx_SETR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SENTx_IOV (rh) */
#define RBA_REG_SRC_SENTx_IOV_POS                                          RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_SENTx_IOV_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SENTx_IOVCLR (w) */
#define RBA_REG_SRC_SENTx_IOVCLR_POS                                       RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_SENTx_IOVCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SENTx_SWS (rh) */
#define RBA_REG_SRC_SENTx_SWS_POS                                          RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_SENTx_SWS_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SENTx_SWSCLR (w) */
#define RBA_REG_SRC_SENTx_SWSCLR_POS                                       RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_SENTx_SWSCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SENTx_BUSY (rh) */
#define RBA_REG_SRC_SENTx_BUSY_POS                                         RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_SENTx_BUSY_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_MSCxSRy_SRPN (rw) */
#define RBA_REG_SRC_MSCxSRy_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_MSCxSRy_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_MSCxSRy_SRE (rw) */
#define RBA_REG_SRC_MSCxSRy_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_MSCxSRy_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_MSCxSRy_TOS (rw) */
#define RBA_REG_SRC_MSCxSRy_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_MSCxSRy_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_MSCxSRy_ECC (rwh) */
#define RBA_REG_SRC_MSCxSRy_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_MSCxSRy_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_MSCxSRy_SRR (rh) */
#define RBA_REG_SRC_MSCxSRy_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_MSCxSRy_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_MSCxSRy_CLRR (w) */
#define RBA_REG_SRC_MSCxSRy_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_MSCxSRy_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_MSCxSRy_SETR (w) */
#define RBA_REG_SRC_MSCxSRy_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_MSCxSRy_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_MSCxSRy_IOV (rh) */
#define RBA_REG_SRC_MSCxSRy_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_MSCxSRy_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_MSCxSRy_IOVCLR (w) */
#define RBA_REG_SRC_MSCxSRy_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_MSCxSRy_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_MSCxSRy_SWS (rh) */
#define RBA_REG_SRC_MSCxSRy_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_MSCxSRy_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_MSCxSRy_SWSCLR (w) */
#define RBA_REG_SRC_MSCxSRy_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_MSCxSRy_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_MSCxSRy_BUSY (rh) */
#define RBA_REG_SRC_MSCxSRy_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_MSCxSRy_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CCU6xSRy_SRPN (rw) */
#define RBA_REG_SRC_CCU6xSRy_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_CCU6xSRy_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_CCU6xSRy_SRE (rw) */
#define RBA_REG_SRC_CCU6xSRy_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_CCU6xSRy_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CCU6xSRy_TOS (rw) */
#define RBA_REG_SRC_CCU6xSRy_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_CCU6xSRy_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_CCU6xSRy_ECC (rwh) */
#define RBA_REG_SRC_CCU6xSRy_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_CCU6xSRy_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_CCU6xSRy_SRR (rh) */
#define RBA_REG_SRC_CCU6xSRy_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_CCU6xSRy_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CCU6xSRy_CLRR (w) */
#define RBA_REG_SRC_CCU6xSRy_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CCU6xSRy_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CCU6xSRy_SETR (w) */
#define RBA_REG_SRC_CCU6xSRy_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_CCU6xSRy_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CCU6xSRy_IOV (rh) */
#define RBA_REG_SRC_CCU6xSRy_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_CCU6xSRy_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CCU6xSRy_IOVCLR (w) */
#define RBA_REG_SRC_CCU6xSRy_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_CCU6xSRy_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CCU6xSRy_SWS (rh) */
#define RBA_REG_SRC_CCU6xSRy_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_CCU6xSRy_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CCU6xSRy_SWSCLR (w) */
#define RBA_REG_SRC_CCU6xSRy_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_CCU6xSRy_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CCU6xSRy_BUSY (rh) */
#define RBA_REG_SRC_CCU6xSRy_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_CCU6xSRy_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xCIRQ_SRPN (rw) */
#define RBA_REG_SRC_GPT12xCIRQ_SRPN_POS                                    RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GPT12xCIRQ_SRPN_LEN                                    RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GPT12xCIRQ_SRE (rw) */
#define RBA_REG_SRC_GPT12xCIRQ_SRE_POS                                     RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GPT12xCIRQ_SRE_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xCIRQ_TOS (rw) */
#define RBA_REG_SRC_GPT12xCIRQ_TOS_POS                                     RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GPT12xCIRQ_TOS_LEN                                     RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GPT12xCIRQ_ECC (rwh) */
#define RBA_REG_SRC_GPT12xCIRQ_ECC_POS                                     RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GPT12xCIRQ_ECC_LEN                                     RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GPT12xCIRQ_SRR (rh) */
#define RBA_REG_SRC_GPT12xCIRQ_SRR_POS                                     RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GPT12xCIRQ_SRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xCIRQ_CLRR (w) */
#define RBA_REG_SRC_GPT12xCIRQ_CLRR_POS                                    RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GPT12xCIRQ_CLRR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xCIRQ_SETR (w) */
#define RBA_REG_SRC_GPT12xCIRQ_SETR_POS                                    RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GPT12xCIRQ_SETR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xCIRQ_IOV (rh) */
#define RBA_REG_SRC_GPT12xCIRQ_IOV_POS                                     RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GPT12xCIRQ_IOV_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xCIRQ_IOVCLR (w) */
#define RBA_REG_SRC_GPT12xCIRQ_IOVCLR_POS                                  RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GPT12xCIRQ_IOVCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xCIRQ_SWS (rh) */
#define RBA_REG_SRC_GPT12xCIRQ_SWS_POS                                     RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GPT12xCIRQ_SWS_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xCIRQ_SWSCLR (w) */
#define RBA_REG_SRC_GPT12xCIRQ_SWSCLR_POS                                  RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GPT12xCIRQ_SWSCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xCIRQ_BUSY (rh) */
#define RBA_REG_SRC_GPT12xCIRQ_BUSY_POS                                    RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GPT12xCIRQ_BUSY_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT2_SRPN (rw) */
#define RBA_REG_SRC_GPT12xT2_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GPT12xT2_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GPT12xT2_SRE (rw) */
#define RBA_REG_SRC_GPT12xT2_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GPT12xT2_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT2_TOS (rw) */
#define RBA_REG_SRC_GPT12xT2_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GPT12xT2_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GPT12xT2_ECC (rwh) */
#define RBA_REG_SRC_GPT12xT2_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GPT12xT2_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GPT12xT2_SRR (rh) */
#define RBA_REG_SRC_GPT12xT2_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GPT12xT2_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT2_CLRR (w) */
#define RBA_REG_SRC_GPT12xT2_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GPT12xT2_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT2_SETR (w) */
#define RBA_REG_SRC_GPT12xT2_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GPT12xT2_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT2_IOV (rh) */
#define RBA_REG_SRC_GPT12xT2_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GPT12xT2_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT2_IOVCLR (w) */
#define RBA_REG_SRC_GPT12xT2_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GPT12xT2_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT2_SWS (rh) */
#define RBA_REG_SRC_GPT12xT2_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GPT12xT2_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT2_SWSCLR (w) */
#define RBA_REG_SRC_GPT12xT2_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GPT12xT2_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT2_BUSY (rh) */
#define RBA_REG_SRC_GPT12xT2_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GPT12xT2_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT3_SRPN (rw) */
#define RBA_REG_SRC_GPT12xT3_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GPT12xT3_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GPT12xT3_SRE (rw) */
#define RBA_REG_SRC_GPT12xT3_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GPT12xT3_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT3_TOS (rw) */
#define RBA_REG_SRC_GPT12xT3_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GPT12xT3_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GPT12xT3_ECC (rwh) */
#define RBA_REG_SRC_GPT12xT3_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GPT12xT3_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GPT12xT3_SRR (rh) */
#define RBA_REG_SRC_GPT12xT3_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GPT12xT3_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT3_CLRR (w) */
#define RBA_REG_SRC_GPT12xT3_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GPT12xT3_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT3_SETR (w) */
#define RBA_REG_SRC_GPT12xT3_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GPT12xT3_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT3_IOV (rh) */
#define RBA_REG_SRC_GPT12xT3_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GPT12xT3_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT3_IOVCLR (w) */
#define RBA_REG_SRC_GPT12xT3_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GPT12xT3_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT3_SWS (rh) */
#define RBA_REG_SRC_GPT12xT3_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GPT12xT3_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT3_SWSCLR (w) */
#define RBA_REG_SRC_GPT12xT3_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GPT12xT3_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT3_BUSY (rh) */
#define RBA_REG_SRC_GPT12xT3_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GPT12xT3_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT4_SRPN (rw) */
#define RBA_REG_SRC_GPT12xT4_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GPT12xT4_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GPT12xT4_SRE (rw) */
#define RBA_REG_SRC_GPT12xT4_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GPT12xT4_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT4_TOS (rw) */
#define RBA_REG_SRC_GPT12xT4_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GPT12xT4_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GPT12xT4_ECC (rwh) */
#define RBA_REG_SRC_GPT12xT4_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GPT12xT4_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GPT12xT4_SRR (rh) */
#define RBA_REG_SRC_GPT12xT4_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GPT12xT4_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT4_CLRR (w) */
#define RBA_REG_SRC_GPT12xT4_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GPT12xT4_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT4_SETR (w) */
#define RBA_REG_SRC_GPT12xT4_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GPT12xT4_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT4_IOV (rh) */
#define RBA_REG_SRC_GPT12xT4_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GPT12xT4_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT4_IOVCLR (w) */
#define RBA_REG_SRC_GPT12xT4_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GPT12xT4_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT4_SWS (rh) */
#define RBA_REG_SRC_GPT12xT4_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GPT12xT4_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT4_SWSCLR (w) */
#define RBA_REG_SRC_GPT12xT4_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GPT12xT4_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT4_BUSY (rh) */
#define RBA_REG_SRC_GPT12xT4_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GPT12xT4_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT5_SRPN (rw) */
#define RBA_REG_SRC_GPT12xT5_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GPT12xT5_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GPT12xT5_SRE (rw) */
#define RBA_REG_SRC_GPT12xT5_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GPT12xT5_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT5_TOS (rw) */
#define RBA_REG_SRC_GPT12xT5_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GPT12xT5_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GPT12xT5_ECC (rwh) */
#define RBA_REG_SRC_GPT12xT5_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GPT12xT5_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GPT12xT5_SRR (rh) */
#define RBA_REG_SRC_GPT12xT5_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GPT12xT5_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT5_CLRR (w) */
#define RBA_REG_SRC_GPT12xT5_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GPT12xT5_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT5_SETR (w) */
#define RBA_REG_SRC_GPT12xT5_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GPT12xT5_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT5_IOV (rh) */
#define RBA_REG_SRC_GPT12xT5_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GPT12xT5_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT5_IOVCLR (w) */
#define RBA_REG_SRC_GPT12xT5_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GPT12xT5_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT5_SWS (rh) */
#define RBA_REG_SRC_GPT12xT5_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GPT12xT5_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT5_SWSCLR (w) */
#define RBA_REG_SRC_GPT12xT5_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GPT12xT5_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT5_BUSY (rh) */
#define RBA_REG_SRC_GPT12xT5_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GPT12xT5_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT6_SRPN (rw) */
#define RBA_REG_SRC_GPT12xT6_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GPT12xT6_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GPT12xT6_SRE (rw) */
#define RBA_REG_SRC_GPT12xT6_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GPT12xT6_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT6_TOS (rw) */
#define RBA_REG_SRC_GPT12xT6_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GPT12xT6_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GPT12xT6_ECC (rwh) */
#define RBA_REG_SRC_GPT12xT6_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GPT12xT6_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GPT12xT6_SRR (rh) */
#define RBA_REG_SRC_GPT12xT6_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GPT12xT6_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT6_CLRR (w) */
#define RBA_REG_SRC_GPT12xT6_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GPT12xT6_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT6_SETR (w) */
#define RBA_REG_SRC_GPT12xT6_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GPT12xT6_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT6_IOV (rh) */
#define RBA_REG_SRC_GPT12xT6_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GPT12xT6_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT6_IOVCLR (w) */
#define RBA_REG_SRC_GPT12xT6_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GPT12xT6_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT6_SWS (rh) */
#define RBA_REG_SRC_GPT12xT6_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GPT12xT6_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT6_SWSCLR (w) */
#define RBA_REG_SRC_GPT12xT6_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GPT12xT6_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPT12xT6_BUSY (rh) */
#define RBA_REG_SRC_GPT12xT6_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GPT12xT6_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_STMxSRy_SRPN (rw) */
#define RBA_REG_SRC_STMxSRy_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_STMxSRy_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_STMxSRy_SRE (rw) */
#define RBA_REG_SRC_STMxSRy_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_STMxSRy_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_STMxSRy_TOS (rw) */
#define RBA_REG_SRC_STMxSRy_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_STMxSRy_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_STMxSRy_ECC (rwh) */
#define RBA_REG_SRC_STMxSRy_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_STMxSRy_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_STMxSRy_SRR (rh) */
#define RBA_REG_SRC_STMxSRy_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_STMxSRy_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_STMxSRy_CLRR (w) */
#define RBA_REG_SRC_STMxSRy_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_STMxSRy_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_STMxSRy_SETR (w) */
#define RBA_REG_SRC_STMxSRy_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_STMxSRy_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_STMxSRy_IOV (rh) */
#define RBA_REG_SRC_STMxSRy_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_STMxSRy_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_STMxSRy_IOVCLR (w) */
#define RBA_REG_SRC_STMxSRy_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_STMxSRy_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_STMxSRy_SWS (rh) */
#define RBA_REG_SRC_STMxSRy_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_STMxSRy_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_STMxSRy_SWSCLR (w) */
#define RBA_REG_SRC_STMxSRy_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_STMxSRy_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_STMxSRy_BUSY (rh) */
#define RBA_REG_SRC_STMxSRy_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_STMxSRy_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_FCE_SRPN (rw) */
#define RBA_REG_SRC_FCE_SRPN_POS                                           RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_FCE_SRPN_LEN                                           RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_FCE_SRE (rw) */
#define RBA_REG_SRC_FCE_SRE_POS                                            RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_FCE_SRE_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_FCE_TOS (rw) */
#define RBA_REG_SRC_FCE_TOS_POS                                            RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_FCE_TOS_LEN                                            RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_FCE_ECC (rwh) */
#define RBA_REG_SRC_FCE_ECC_POS                                            RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_FCE_ECC_LEN                                            RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_FCE_SRR (rh) */
#define RBA_REG_SRC_FCE_SRR_POS                                            RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_FCE_SRR_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_FCE_CLRR (w) */
#define RBA_REG_SRC_FCE_CLRR_POS                                           RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_FCE_CLRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_FCE_SETR (w) */
#define RBA_REG_SRC_FCE_SETR_POS                                           RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_FCE_SETR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_FCE_IOV (rh) */
#define RBA_REG_SRC_FCE_IOV_POS                                            RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_FCE_IOV_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_FCE_IOVCLR (w) */
#define RBA_REG_SRC_FCE_IOVCLR_POS                                         RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_FCE_IOVCLR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_FCE_SWS (rh) */
#define RBA_REG_SRC_FCE_SWS_POS                                            RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_FCE_SWS_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_FCE_SWSCLR (w) */
#define RBA_REG_SRC_FCE_SWSCLR_POS                                         RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_FCE_SWSCLR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_FCE_BUSY (rh) */
#define RBA_REG_SRC_FCE_BUSY_POS                                           RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_FCE_BUSY_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMEx_SRPN (rw) */
#define RBA_REG_SRC_SDMAMEx_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_SDMAMEx_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_SDMAMEx_SRE (rw) */
#define RBA_REG_SRC_SDMAMEx_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_SDMAMEx_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMEx_TOS (rw) */
#define RBA_REG_SRC_SDMAMEx_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_SDMAMEx_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_SDMAMEx_ECC (rwh) */
#define RBA_REG_SRC_SDMAMEx_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_SDMAMEx_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_SDMAMEx_SRR (rh) */
#define RBA_REG_SRC_SDMAMEx_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_SDMAMEx_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMEx_CLRR (w) */
#define RBA_REG_SRC_SDMAMEx_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_SDMAMEx_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMEx_SETR (w) */
#define RBA_REG_SRC_SDMAMEx_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_SDMAMEx_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMEx_IOV (rh) */
#define RBA_REG_SRC_SDMAMEx_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_SDMAMEx_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMEx_IOVCLR (w) */
#define RBA_REG_SRC_SDMAMEx_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_SDMAMEx_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMEx_SWS (rh) */
#define RBA_REG_SRC_SDMAMEx_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_SDMAMEx_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMEx_SWSCLR (w) */
#define RBA_REG_SRC_SDMAMEx_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_SDMAMEx_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMEx_BUSY (rh) */
#define RBA_REG_SRC_SDMAMEx_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_SDMAMEx_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMEx_SRPN (rw) */
#define RBA_REG_SRC_DMAMEx_SRPN_POS                                        RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_DMAMEx_SRPN_LEN                                        RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_DMAMEx_SRE (rw) */
#define RBA_REG_SRC_DMAMEx_SRE_POS                                         RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_DMAMEx_SRE_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMEx_TOS (rw) */
#define RBA_REG_SRC_DMAMEx_TOS_POS                                         RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_DMAMEx_TOS_LEN                                         RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_DMAMEx_ECC (rwh) */
#define RBA_REG_SRC_DMAMEx_ECC_POS                                         RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_DMAMEx_ECC_LEN                                         RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_DMAMEx_SRR (rh) */
#define RBA_REG_SRC_DMAMEx_SRR_POS                                         RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_DMAMEx_SRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMEx_CLRR (w) */
#define RBA_REG_SRC_DMAMEx_CLRR_POS                                        RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_DMAMEx_CLRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMEx_SETR (w) */
#define RBA_REG_SRC_DMAMEx_SETR_POS                                        RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_DMAMEx_SETR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMEx_IOV (rh) */
#define RBA_REG_SRC_DMAMEx_IOV_POS                                         RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_DMAMEx_IOV_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMEx_IOVCLR (w) */
#define RBA_REG_SRC_DMAMEx_IOVCLR_POS                                      RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_DMAMEx_IOVCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMEx_SWS (rh) */
#define RBA_REG_SRC_DMAMEx_SWS_POS                                         RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_DMAMEx_SWS_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMEx_SWSCLR (w) */
#define RBA_REG_SRC_DMAMEx_SWSCLR_POS                                      RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_DMAMEx_SWSCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMEx_BUSY (rh) */
#define RBA_REG_SRC_DMAMEx_BUSY_POS                                        RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_DMAMEx_BUSY_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMExCHy_SRPN (rw) */
#define RBA_REG_SRC_SDMAMExCHy_SRPN_POS                                    RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_SDMAMExCHy_SRPN_LEN                                    RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_SDMAMExCHy_SRE (rw) */
#define RBA_REG_SRC_SDMAMExCHy_SRE_POS                                     RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_SDMAMExCHy_SRE_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMExCHy_TOS (rw) */
#define RBA_REG_SRC_SDMAMExCHy_TOS_POS                                     RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_SDMAMExCHy_TOS_LEN                                     RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_SDMAMExCHy_ECC (rwh) */
#define RBA_REG_SRC_SDMAMExCHy_ECC_POS                                     RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_SDMAMExCHy_ECC_LEN                                     RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_SDMAMExCHy_SRR (rh) */
#define RBA_REG_SRC_SDMAMExCHy_SRR_POS                                     RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_SDMAMExCHy_SRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMExCHy_CLRR (w) */
#define RBA_REG_SRC_SDMAMExCHy_CLRR_POS                                    RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_SDMAMExCHy_CLRR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMExCHy_SETR (w) */
#define RBA_REG_SRC_SDMAMExCHy_SETR_POS                                    RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_SDMAMExCHy_SETR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMExCHy_IOV (rh) */
#define RBA_REG_SRC_SDMAMExCHy_IOV_POS                                     RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_SDMAMExCHy_IOV_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMExCHy_IOVCLR (w) */
#define RBA_REG_SRC_SDMAMExCHy_IOVCLR_POS                                  RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_SDMAMExCHy_IOVCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMExCHy_SWS (rh) */
#define RBA_REG_SRC_SDMAMExCHy_SWS_POS                                     RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_SDMAMExCHy_SWS_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMExCHy_SWSCLR (w) */
#define RBA_REG_SRC_SDMAMExCHy_SWSCLR_POS                                  RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_SDMAMExCHy_SWSCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SDMAMExCHy_BUSY (rh) */
#define RBA_REG_SRC_SDMAMExCHy_BUSY_POS                                    RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_SDMAMExCHy_BUSY_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMExCHy_SRPN (rw) */
#define RBA_REG_SRC_DMAMExCHy_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_DMAMExCHy_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_DMAMExCHy_SRE (rw) */
#define RBA_REG_SRC_DMAMExCHy_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_DMAMExCHy_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMExCHy_TOS (rw) */
#define RBA_REG_SRC_DMAMExCHy_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_DMAMExCHy_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_DMAMExCHy_ECC (rwh) */
#define RBA_REG_SRC_DMAMExCHy_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_DMAMExCHy_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_DMAMExCHy_SRR (rh) */
#define RBA_REG_SRC_DMAMExCHy_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_DMAMExCHy_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMExCHy_CLRR (w) */
#define RBA_REG_SRC_DMAMExCHy_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_DMAMExCHy_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMExCHy_SETR (w) */
#define RBA_REG_SRC_DMAMExCHy_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_DMAMExCHy_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMExCHy_IOV (rh) */
#define RBA_REG_SRC_DMAMExCHy_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_DMAMExCHy_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMExCHy_IOVCLR (w) */
#define RBA_REG_SRC_DMAMExCHy_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_DMAMExCHy_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMExCHy_SWS (rh) */
#define RBA_REG_SRC_DMAMExCHy_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_DMAMExCHy_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMExCHy_SWSCLR (w) */
#define RBA_REG_SRC_DMAMExCHy_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_DMAMExCHy_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DMAMExCHy_BUSY (rh) */
#define RBA_REG_SRC_DMAMExCHy_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_DMAMExCHy_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ETH_SRPN (rw) */
#define RBA_REG_SRC_ETH_SRPN_POS                                           RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ETH_SRPN_LEN                                           RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ETH_SRE (rw) */
#define RBA_REG_SRC_ETH_SRE_POS                                            RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ETH_SRE_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ETH_TOS (rw) */
#define RBA_REG_SRC_ETH_TOS_POS                                            RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ETH_TOS_LEN                                            RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ETH_ECC (rwh) */
#define RBA_REG_SRC_ETH_ECC_POS                                            RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ETH_ECC_LEN                                            RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ETH_SRR (rh) */
#define RBA_REG_SRC_ETH_SRR_POS                                            RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ETH_SRR_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ETH_CLRR (w) */
#define RBA_REG_SRC_ETH_CLRR_POS                                           RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ETH_CLRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ETH_SETR (w) */
#define RBA_REG_SRC_ETH_SETR_POS                                           RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ETH_SETR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ETH_IOV (rh) */
#define RBA_REG_SRC_ETH_IOV_POS                                            RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ETH_IOV_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ETH_IOVCLR (w) */
#define RBA_REG_SRC_ETH_IOVCLR_POS                                         RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ETH_IOVCLR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ETH_SWS (rh) */
#define RBA_REG_SRC_ETH_SWS_POS                                            RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ETH_SWS_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ETH_SWSCLR (w) */
#define RBA_REG_SRC_ETH_SWSCLR_POS                                         RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ETH_SWSCLR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ETH_BUSY (rh) */
#define RBA_REG_SRC_ETH_BUSY_POS                                           RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ETH_BUSY_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CANINTx_SRPN (rw) */
#define RBA_REG_SRC_CANINTx_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_CANINTx_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_CANINTx_SRE (rw) */
#define RBA_REG_SRC_CANINTx_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_CANINTx_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CANINTx_TOS (rw) */
#define RBA_REG_SRC_CANINTx_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_CANINTx_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_CANINTx_ECC (rwh) */
#define RBA_REG_SRC_CANINTx_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_CANINTx_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_CANINTx_SRR (rh) */
#define RBA_REG_SRC_CANINTx_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_CANINTx_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CANINTx_CLRR (w) */
#define RBA_REG_SRC_CANINTx_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CANINTx_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CANINTx_SETR (w) */
#define RBA_REG_SRC_CANINTx_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_CANINTx_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CANINTx_IOV (rh) */
#define RBA_REG_SRC_CANINTx_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_CANINTx_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CANINTx_IOVCLR (w) */
#define RBA_REG_SRC_CANINTx_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_CANINTx_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CANINTx_SWS (rh) */
#define RBA_REG_SRC_CANINTx_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_CANINTx_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CANINTx_SWSCLR (w) */
#define RBA_REG_SRC_CANINTx_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_CANINTx_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CANINTx_BUSY (rh) */
#define RBA_REG_SRC_CANINTx_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_CANINTx_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCGxSRy_SRPN (rw) */
#define RBA_REG_SRC_VADCGxSRy_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_VADCGxSRy_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_VADCGxSRy_SRE (rw) */
#define RBA_REG_SRC_VADCGxSRy_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_VADCGxSRy_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCGxSRy_TOS (rw) */
#define RBA_REG_SRC_VADCGxSRy_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_VADCGxSRy_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_VADCGxSRy_ECC (rwh) */
#define RBA_REG_SRC_VADCGxSRy_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_VADCGxSRy_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_VADCGxSRy_SRR (rh) */
#define RBA_REG_SRC_VADCGxSRy_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_VADCGxSRy_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCGxSRy_CLRR (w) */
#define RBA_REG_SRC_VADCGxSRy_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_VADCGxSRy_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCGxSRy_SETR (w) */
#define RBA_REG_SRC_VADCGxSRy_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_VADCGxSRy_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCGxSRy_IOV (rh) */
#define RBA_REG_SRC_VADCGxSRy_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_VADCGxSRy_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCGxSRy_IOVCLR (w) */
#define RBA_REG_SRC_VADCGxSRy_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_VADCGxSRy_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCGxSRy_SWS (rh) */
#define RBA_REG_SRC_VADCGxSRy_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_VADCGxSRy_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCGxSRy_SWSCLR (w) */
#define RBA_REG_SRC_VADCGxSRy_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_VADCGxSRy_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCGxSRy_BUSY (rh) */
#define RBA_REG_SRC_VADCGxSRy_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_VADCGxSRy_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCCGxSRy_SRPN (rw) */
#define RBA_REG_SRC_VADCCGxSRy_SRPN_POS                                    RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_VADCCGxSRy_SRPN_LEN                                    RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_VADCCGxSRy_SRE (rw) */
#define RBA_REG_SRC_VADCCGxSRy_SRE_POS                                     RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_VADCCGxSRy_SRE_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCCGxSRy_TOS (rw) */
#define RBA_REG_SRC_VADCCGxSRy_TOS_POS                                     RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_VADCCGxSRy_TOS_LEN                                     RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_VADCCGxSRy_ECC (rwh) */
#define RBA_REG_SRC_VADCCGxSRy_ECC_POS                                     RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_VADCCGxSRy_ECC_LEN                                     RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_VADCCGxSRy_SRR (rh) */
#define RBA_REG_SRC_VADCCGxSRy_SRR_POS                                     RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_VADCCGxSRy_SRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCCGxSRy_CLRR (w) */
#define RBA_REG_SRC_VADCCGxSRy_CLRR_POS                                    RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_VADCCGxSRy_CLRR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCCGxSRy_SETR (w) */
#define RBA_REG_SRC_VADCCGxSRy_SETR_POS                                    RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_VADCCGxSRy_SETR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCCGxSRy_IOV (rh) */
#define RBA_REG_SRC_VADCCGxSRy_IOV_POS                                     RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_VADCCGxSRy_IOV_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCCGxSRy_IOVCLR (w) */
#define RBA_REG_SRC_VADCCGxSRy_IOVCLR_POS                                  RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_VADCCGxSRy_IOVCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCCGxSRy_SWS (rh) */
#define RBA_REG_SRC_VADCCGxSRy_SWS_POS                                     RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_VADCCGxSRy_SWS_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCCGxSRy_SWSCLR (w) */
#define RBA_REG_SRC_VADCCGxSRy_SWSCLR_POS                                  RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_VADCCGxSRy_SWSCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_VADCCGxSRy_BUSY (rh) */
#define RBA_REG_SRC_VADCCGxSRy_BUSY_POS                                    RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_VADCCGxSRy_BUSY_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRMx_SRPN (rw) */
#define RBA_REG_SRC_DSADCSRMx_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_DSADCSRMx_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_DSADCSRMx_SRE (rw) */
#define RBA_REG_SRC_DSADCSRMx_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_DSADCSRMx_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRMx_TOS (rw) */
#define RBA_REG_SRC_DSADCSRMx_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_DSADCSRMx_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_DSADCSRMx_ECC (rwh) */
#define RBA_REG_SRC_DSADCSRMx_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_DSADCSRMx_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_DSADCSRMx_SRR (rh) */
#define RBA_REG_SRC_DSADCSRMx_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_DSADCSRMx_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRMx_CLRR (w) */
#define RBA_REG_SRC_DSADCSRMx_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_DSADCSRMx_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRMx_SETR (w) */
#define RBA_REG_SRC_DSADCSRMx_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_DSADCSRMx_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRMx_IOV (rh) */
#define RBA_REG_SRC_DSADCSRMx_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_DSADCSRMx_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRMx_IOVCLR (w) */
#define RBA_REG_SRC_DSADCSRMx_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_DSADCSRMx_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRMx_SWS (rh) */
#define RBA_REG_SRC_DSADCSRMx_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_DSADCSRMx_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRMx_SWSCLR (w) */
#define RBA_REG_SRC_DSADCSRMx_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_DSADCSRMx_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRMx_BUSY (rh) */
#define RBA_REG_SRC_DSADCSRMx_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_DSADCSRMx_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRAx_SRPN (rw) */
#define RBA_REG_SRC_DSADCSRAx_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_DSADCSRAx_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_DSADCSRAx_SRE (rw) */
#define RBA_REG_SRC_DSADCSRAx_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_DSADCSRAx_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRAx_TOS (rw) */
#define RBA_REG_SRC_DSADCSRAx_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_DSADCSRAx_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_DSADCSRAx_ECC (rwh) */
#define RBA_REG_SRC_DSADCSRAx_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_DSADCSRAx_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_DSADCSRAx_SRR (rh) */
#define RBA_REG_SRC_DSADCSRAx_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_DSADCSRAx_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRAx_CLRR (w) */
#define RBA_REG_SRC_DSADCSRAx_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_DSADCSRAx_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRAx_SETR (w) */
#define RBA_REG_SRC_DSADCSRAx_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_DSADCSRAx_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRAx_IOV (rh) */
#define RBA_REG_SRC_DSADCSRAx_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_DSADCSRAx_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRAx_IOVCLR (w) */
#define RBA_REG_SRC_DSADCSRAx_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_DSADCSRAx_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRAx_SWS (rh) */
#define RBA_REG_SRC_DSADCSRAx_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_DSADCSRAx_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRAx_SWSCLR (w) */
#define RBA_REG_SRC_DSADCSRAx_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_DSADCSRAx_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DSADCSRAx_BUSY (rh) */
#define RBA_REG_SRC_DSADCSRAx_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_DSADCSRAx_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYINTy_SRPN (rw) */
#define RBA_REG_SRC_ERAYINTy_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ERAYINTy_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ERAYINTy_SRE (rw) */
#define RBA_REG_SRC_ERAYINTy_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ERAYINTy_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYINTy_TOS (rw) */
#define RBA_REG_SRC_ERAYINTy_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ERAYINTy_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ERAYINTy_ECC (rwh) */
#define RBA_REG_SRC_ERAYINTy_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ERAYINTy_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ERAYINTy_SRR (rh) */
#define RBA_REG_SRC_ERAYINTy_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ERAYINTy_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYINTy_CLRR (w) */
#define RBA_REG_SRC_ERAYINTy_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ERAYINTy_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYINTy_SETR (w) */
#define RBA_REG_SRC_ERAYINTy_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ERAYINTy_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYINTy_IOV (rh) */
#define RBA_REG_SRC_ERAYINTy_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ERAYINTy_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYINTy_IOVCLR (w) */
#define RBA_REG_SRC_ERAYINTy_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ERAYINTy_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYINTy_SWS (rh) */
#define RBA_REG_SRC_ERAYINTy_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ERAYINTy_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYINTy_SWSCLR (w) */
#define RBA_REG_SRC_ERAYINTy_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ERAYINTy_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYINTy_BUSY (rh) */
#define RBA_REG_SRC_ERAYINTy_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ERAYINTy_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYTINTy_SRPN (rw) */
#define RBA_REG_SRC_ERAYTINTy_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ERAYTINTy_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ERAYTINTy_SRE (rw) */
#define RBA_REG_SRC_ERAYTINTy_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ERAYTINTy_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYTINTy_TOS (rw) */
#define RBA_REG_SRC_ERAYTINTy_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ERAYTINTy_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ERAYTINTy_ECC (rwh) */
#define RBA_REG_SRC_ERAYTINTy_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ERAYTINTy_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ERAYTINTy_SRR (rh) */
#define RBA_REG_SRC_ERAYTINTy_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ERAYTINTy_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYTINTy_CLRR (w) */
#define RBA_REG_SRC_ERAYTINTy_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ERAYTINTy_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYTINTy_SETR (w) */
#define RBA_REG_SRC_ERAYTINTy_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ERAYTINTy_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYTINTy_IOV (rh) */
#define RBA_REG_SRC_ERAYTINTy_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ERAYTINTy_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYTINTy_IOVCLR (w) */
#define RBA_REG_SRC_ERAYTINTy_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ERAYTINTy_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYTINTy_SWS (rh) */
#define RBA_REG_SRC_ERAYTINTy_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ERAYTINTy_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYTINTy_SWSCLR (w) */
#define RBA_REG_SRC_ERAYTINTy_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ERAYTINTy_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYTINTy_BUSY (rh) */
#define RBA_REG_SRC_ERAYTINTy_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ERAYTINTy_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYNDATy_SRPN (rw) */
#define RBA_REG_SRC_ERAYNDATy_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ERAYNDATy_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ERAYNDATy_SRE (rw) */
#define RBA_REG_SRC_ERAYNDATy_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ERAYNDATy_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYNDATy_TOS (rw) */
#define RBA_REG_SRC_ERAYNDATy_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ERAYNDATy_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ERAYNDATy_ECC (rwh) */
#define RBA_REG_SRC_ERAYNDATy_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ERAYNDATy_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ERAYNDATy_SRR (rh) */
#define RBA_REG_SRC_ERAYNDATy_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ERAYNDATy_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYNDATy_CLRR (w) */
#define RBA_REG_SRC_ERAYNDATy_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ERAYNDATy_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYNDATy_SETR (w) */
#define RBA_REG_SRC_ERAYNDATy_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ERAYNDATy_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYNDATy_IOV (rh) */
#define RBA_REG_SRC_ERAYNDATy_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ERAYNDATy_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYNDATy_IOVCLR (w) */
#define RBA_REG_SRC_ERAYNDATy_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ERAYNDATy_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYNDATy_SWS (rh) */
#define RBA_REG_SRC_ERAYNDATy_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ERAYNDATy_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYNDATy_SWSCLR (w) */
#define RBA_REG_SRC_ERAYNDATy_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ERAYNDATy_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYNDATy_BUSY (rh) */
#define RBA_REG_SRC_ERAYNDATy_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ERAYNDATy_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYMBSCy_SRPN (rw) */
#define RBA_REG_SRC_ERAYMBSCy_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ERAYMBSCy_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ERAYMBSCy_SRE (rw) */
#define RBA_REG_SRC_ERAYMBSCy_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ERAYMBSCy_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYMBSCy_TOS (rw) */
#define RBA_REG_SRC_ERAYMBSCy_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ERAYMBSCy_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ERAYMBSCy_ECC (rwh) */
#define RBA_REG_SRC_ERAYMBSCy_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ERAYMBSCy_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ERAYMBSCy_SRR (rh) */
#define RBA_REG_SRC_ERAYMBSCy_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ERAYMBSCy_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYMBSCy_CLRR (w) */
#define RBA_REG_SRC_ERAYMBSCy_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ERAYMBSCy_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYMBSCy_SETR (w) */
#define RBA_REG_SRC_ERAYMBSCy_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ERAYMBSCy_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYMBSCy_IOV (rh) */
#define RBA_REG_SRC_ERAYMBSCy_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ERAYMBSCy_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYMBSCy_IOVCLR (w) */
#define RBA_REG_SRC_ERAYMBSCy_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ERAYMBSCy_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYMBSCy_SWS (rh) */
#define RBA_REG_SRC_ERAYMBSCy_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ERAYMBSCy_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYMBSCy_SWSCLR (w) */
#define RBA_REG_SRC_ERAYMBSCy_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ERAYMBSCy_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYMBSCy_BUSY (rh) */
#define RBA_REG_SRC_ERAYMBSCy_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ERAYMBSCy_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYOBUSY_SRPN (rw) */
#define RBA_REG_SRC_ERAYOBUSY_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ERAYOBUSY_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ERAYOBUSY_SRE (rw) */
#define RBA_REG_SRC_ERAYOBUSY_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ERAYOBUSY_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYOBUSY_TOS (rw) */
#define RBA_REG_SRC_ERAYOBUSY_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ERAYOBUSY_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ERAYOBUSY_ECC (rwh) */
#define RBA_REG_SRC_ERAYOBUSY_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ERAYOBUSY_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ERAYOBUSY_SRR (rh) */
#define RBA_REG_SRC_ERAYOBUSY_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ERAYOBUSY_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYOBUSY_CLRR (w) */
#define RBA_REG_SRC_ERAYOBUSY_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ERAYOBUSY_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYOBUSY_SETR (w) */
#define RBA_REG_SRC_ERAYOBUSY_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ERAYOBUSY_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYOBUSY_IOV (rh) */
#define RBA_REG_SRC_ERAYOBUSY_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ERAYOBUSY_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYOBUSY_IOVCLR (w) */
#define RBA_REG_SRC_ERAYOBUSY_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ERAYOBUSY_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYOBUSY_SWS (rh) */
#define RBA_REG_SRC_ERAYOBUSY_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ERAYOBUSY_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYOBUSY_SWSCLR (w) */
#define RBA_REG_SRC_ERAYOBUSY_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ERAYOBUSY_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYOBUSY_BUSY (rh) */
#define RBA_REG_SRC_ERAYOBUSY_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ERAYOBUSY_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYIBUSY_SRPN (rw) */
#define RBA_REG_SRC_ERAYIBUSY_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_ERAYIBUSY_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_ERAYIBUSY_SRE (rw) */
#define RBA_REG_SRC_ERAYIBUSY_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_ERAYIBUSY_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYIBUSY_TOS (rw) */
#define RBA_REG_SRC_ERAYIBUSY_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_ERAYIBUSY_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_ERAYIBUSY_ECC (rwh) */
#define RBA_REG_SRC_ERAYIBUSY_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ERAYIBUSY_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_ERAYIBUSY_SRR (rh) */
#define RBA_REG_SRC_ERAYIBUSY_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_ERAYIBUSY_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYIBUSY_CLRR (w) */
#define RBA_REG_SRC_ERAYIBUSY_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_ERAYIBUSY_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYIBUSY_SETR (w) */
#define RBA_REG_SRC_ERAYIBUSY_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_ERAYIBUSY_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYIBUSY_IOV (rh) */
#define RBA_REG_SRC_ERAYIBUSY_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_ERAYIBUSY_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYIBUSY_IOVCLR (w) */
#define RBA_REG_SRC_ERAYIBUSY_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_ERAYIBUSY_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYIBUSY_SWS (rh) */
#define RBA_REG_SRC_ERAYIBUSY_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_ERAYIBUSY_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYIBUSY_SWSCLR (w) */
#define RBA_REG_SRC_ERAYIBUSY_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_ERAYIBUSY_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_ERAYIBUSY_BUSY (rh) */
#define RBA_REG_SRC_ERAYIBUSY_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_ERAYIBUSY_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PMU0x_SRPN (rw) */
#define RBA_REG_SRC_PMU0x_SRPN_POS                                         RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_PMU0x_SRPN_LEN                                         RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_PMU0x_SRE (rw) */
#define RBA_REG_SRC_PMU0x_SRE_POS                                          RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_PMU0x_SRE_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PMU0x_TOS (rw) */
#define RBA_REG_SRC_PMU0x_TOS_POS                                          RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_PMU0x_TOS_LEN                                          RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_PMU0x_ECC (rwh) */
#define RBA_REG_SRC_PMU0x_ECC_POS                                          RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_PMU0x_ECC_LEN                                          RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_PMU0x_SRR (rh) */
#define RBA_REG_SRC_PMU0x_SRR_POS                                          RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_PMU0x_SRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PMU0x_CLRR (w) */
#define RBA_REG_SRC_PMU0x_CLRR_POS                                         RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_PMU0x_CLRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PMU0x_SETR (w) */
#define RBA_REG_SRC_PMU0x_SETR_POS                                         RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_PMU0x_SETR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PMU0x_IOV (rh) */
#define RBA_REG_SRC_PMU0x_IOV_POS                                          RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_PMU0x_IOV_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PMU0x_IOVCLR (w) */
#define RBA_REG_SRC_PMU0x_IOVCLR_POS                                       RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_PMU0x_IOVCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PMU0x_SWS (rh) */
#define RBA_REG_SRC_PMU0x_SWS_POS                                          RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_PMU0x_SWS_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PMU0x_SWSCLR (w) */
#define RBA_REG_SRC_PMU0x_SWSCLR_POS                                       RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_PMU0x_SWSCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PMU0x_BUSY (rh) */
#define RBA_REG_SRC_PMU0x_BUSY_POS                                         RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_PMU0x_BUSY_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BMU_SRPN (rw) */
#define RBA_REG_SRC_BMU_SRPN_POS                                           RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_BMU_SRPN_LEN                                           RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_BMU_SRE (rw) */
#define RBA_REG_SRC_BMU_SRE_POS                                            RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_BMU_SRE_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BMU_TOS (rw) */
#define RBA_REG_SRC_BMU_TOS_POS                                            RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_BMU_TOS_LEN                                            RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_BMU_ECC (rwh) */
#define RBA_REG_SRC_BMU_ECC_POS                                            RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_BMU_ECC_LEN                                            RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_BMU_SRR (rh) */
#define RBA_REG_SRC_BMU_SRR_POS                                            RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_BMU_SRR_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BMU_CLRR (w) */
#define RBA_REG_SRC_BMU_CLRR_POS                                           RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_BMU_CLRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BMU_SETR (w) */
#define RBA_REG_SRC_BMU_SETR_POS                                           RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_BMU_SETR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BMU_IOV (rh) */
#define RBA_REG_SRC_BMU_IOV_POS                                            RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_BMU_IOV_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BMU_IOVCLR (w) */
#define RBA_REG_SRC_BMU_IOVCLR_POS                                         RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_BMU_IOVCLR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BMU_SWS (rh) */
#define RBA_REG_SRC_BMU_SWS_POS                                            RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_BMU_SWS_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BMU_SWSCLR (w) */
#define RBA_REG_SRC_BMU_SWSCLR_POS                                         RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_BMU_SWSCLR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_BMU_BUSY (rh) */
#define RBA_REG_SRC_BMU_BUSY_POS                                           RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_BMU_BUSY_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSMx_SRPN (rw) */
#define RBA_REG_SRC_HSMx_SRPN_POS                                          RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_HSMx_SRPN_LEN                                          RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_HSMx_SRE (rw) */
#define RBA_REG_SRC_HSMx_SRE_POS                                           RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_HSMx_SRE_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSMx_TOS (rw) */
#define RBA_REG_SRC_HSMx_TOS_POS                                           RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_HSMx_TOS_LEN                                           RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_HSMx_ECC (rwh) */
#define RBA_REG_SRC_HSMx_ECC_POS                                           RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_HSMx_ECC_LEN                                           RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_HSMx_SRR (rh) */
#define RBA_REG_SRC_HSMx_SRR_POS                                           RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_HSMx_SRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSMx_CLRR (w) */
#define RBA_REG_SRC_HSMx_CLRR_POS                                          RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_HSMx_CLRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSMx_SETR (w) */
#define RBA_REG_SRC_HSMx_SETR_POS                                          RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_HSMx_SETR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSMx_IOV (rh) */
#define RBA_REG_SRC_HSMx_IOV_POS                                           RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_HSMx_IOV_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSMx_IOVCLR (w) */
#define RBA_REG_SRC_HSMx_IOVCLR_POS                                        RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_HSMx_IOVCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSMx_SWS (rh) */
#define RBA_REG_SRC_HSMx_SWS_POS                                           RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_HSMx_SWS_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSMx_SWSCLR (w) */
#define RBA_REG_SRC_HSMx_SWSCLR_POS                                        RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_HSMx_SWSCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_HSMx_BUSY (rh) */
#define RBA_REG_SRC_HSMx_BUSY_POS                                          RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_HSMx_BUSY_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUDTS_SRPN (rw) */
#define RBA_REG_SRC_SCUDTS_SRPN_POS                                        RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_SCUDTS_SRPN_LEN                                        RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_SCUDTS_SRE (rw) */
#define RBA_REG_SRC_SCUDTS_SRE_POS                                         RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_SCUDTS_SRE_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUDTS_TOS (rw) */
#define RBA_REG_SRC_SCUDTS_TOS_POS                                         RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_SCUDTS_TOS_LEN                                         RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_SCUDTS_ECC (rwh) */
#define RBA_REG_SRC_SCUDTS_ECC_POS                                         RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_SCUDTS_ECC_LEN                                         RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_SCUDTS_SRR (rh) */
#define RBA_REG_SRC_SCUDTS_SRR_POS                                         RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_SCUDTS_SRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUDTS_CLRR (w) */
#define RBA_REG_SRC_SCUDTS_CLRR_POS                                        RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_SCUDTS_CLRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUDTS_SETR (w) */
#define RBA_REG_SRC_SCUDTS_SETR_POS                                        RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_SCUDTS_SETR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUDTS_IOV (rh) */
#define RBA_REG_SRC_SCUDTS_IOV_POS                                         RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_SCUDTS_IOV_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUDTS_IOVCLR (w) */
#define RBA_REG_SRC_SCUDTS_IOVCLR_POS                                      RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_SCUDTS_IOVCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUDTS_SWS (rh) */
#define RBA_REG_SRC_SCUDTS_SWS_POS                                         RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_SCUDTS_SWS_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUDTS_SWSCLR (w) */
#define RBA_REG_SRC_SCUDTS_SWSCLR_POS                                      RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_SCUDTS_SWSCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUDTS_BUSY (rh) */
#define RBA_REG_SRC_SCUDTS_BUSY_POS                                        RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_SCUDTS_BUSY_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUERUx_SRPN (rw) */
#define RBA_REG_SRC_SCUERUx_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_SCUERUx_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_SCUERUx_SRE (rw) */
#define RBA_REG_SRC_SCUERUx_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_SCUERUx_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUERUx_TOS (rw) */
#define RBA_REG_SRC_SCUERUx_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_SCUERUx_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_SCUERUx_ECC (rwh) */
#define RBA_REG_SRC_SCUERUx_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_SCUERUx_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_SCUERUx_SRR (rh) */
#define RBA_REG_SRC_SCUERUx_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_SCUERUx_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUERUx_CLRR (w) */
#define RBA_REG_SRC_SCUERUx_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_SCUERUx_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUERUx_SETR (w) */
#define RBA_REG_SRC_SCUERUx_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_SCUERUx_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUERUx_IOV (rh) */
#define RBA_REG_SRC_SCUERUx_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_SCUERUx_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUERUx_IOVCLR (w) */
#define RBA_REG_SRC_SCUERUx_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_SCUERUx_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUERUx_SWS (rh) */
#define RBA_REG_SRC_SCUERUx_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_SCUERUx_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUERUx_SWSCLR (w) */
#define RBA_REG_SRC_SCUERUx_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_SCUERUx_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SCUERUx_BUSY (rh) */
#define RBA_REG_SRC_SCUERUx_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_SCUERUx_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SMUx_SRPN (rw) */
#define RBA_REG_SRC_SMUx_SRPN_POS                                          RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_SMUx_SRPN_LEN                                          RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_SMUx_SRE (rw) */
#define RBA_REG_SRC_SMUx_SRE_POS                                           RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_SMUx_SRE_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SMUx_TOS (rw) */
#define RBA_REG_SRC_SMUx_TOS_POS                                           RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_SMUx_TOS_LEN                                           RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_SMUx_ECC (rwh) */
#define RBA_REG_SRC_SMUx_ECC_POS                                           RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_SMUx_ECC_LEN                                           RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_SMUx_SRR (rh) */
#define RBA_REG_SRC_SMUx_SRR_POS                                           RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_SMUx_SRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SMUx_CLRR (w) */
#define RBA_REG_SRC_SMUx_CLRR_POS                                          RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_SMUx_CLRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SMUx_SETR (w) */
#define RBA_REG_SRC_SMUx_SETR_POS                                          RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_SMUx_SETR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SMUx_IOV (rh) */
#define RBA_REG_SRC_SMUx_IOV_POS                                           RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_SMUx_IOV_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SMUx_IOVCLR (w) */
#define RBA_REG_SRC_SMUx_IOVCLR_POS                                        RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_SMUx_IOVCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SMUx_SWS (rh) */
#define RBA_REG_SRC_SMUx_SWS_POS                                           RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_SMUx_SWS_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SMUx_SWSCLR (w) */
#define RBA_REG_SRC_SMUx_SWSCLR_POS                                        RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_SMUx_SWSCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_SMUx_BUSY (rh) */
#define RBA_REG_SRC_SMUx_BUSY_POS                                          RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_SMUx_BUSY_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PSI5x_SRPN (rw) */
#define RBA_REG_SRC_PSI5x_SRPN_POS                                         RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_PSI5x_SRPN_LEN                                         RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_PSI5x_SRE (rw) */
#define RBA_REG_SRC_PSI5x_SRE_POS                                          RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_PSI5x_SRE_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PSI5x_TOS (rw) */
#define RBA_REG_SRC_PSI5x_TOS_POS                                          RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_PSI5x_TOS_LEN                                          RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_PSI5x_ECC (rwh) */
#define RBA_REG_SRC_PSI5x_ECC_POS                                          RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_PSI5x_ECC_LEN                                          RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_PSI5x_SRR (rh) */
#define RBA_REG_SRC_PSI5x_SRR_POS                                          RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_PSI5x_SRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PSI5x_CLRR (w) */
#define RBA_REG_SRC_PSI5x_CLRR_POS                                         RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_PSI5x_CLRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PSI5x_SETR (w) */
#define RBA_REG_SRC_PSI5x_SETR_POS                                         RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_PSI5x_SETR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PSI5x_IOV (rh) */
#define RBA_REG_SRC_PSI5x_IOV_POS                                          RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_PSI5x_IOV_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PSI5x_IOVCLR (w) */
#define RBA_REG_SRC_PSI5x_IOVCLR_POS                                       RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_PSI5x_IOVCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PSI5x_SWS (rh) */
#define RBA_REG_SRC_PSI5x_SWS_POS                                          RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_PSI5x_SWS_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PSI5x_SWSCLR (w) */
#define RBA_REG_SRC_PSI5x_SWSCLR_POS                                       RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_PSI5x_SWSCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_PSI5x_BUSY (rh) */
#define RBA_REG_SRC_PSI5x_BUSY_POS                                         RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_PSI5x_BUSY_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DAMx_SRPN (rw) */
#define RBA_REG_SRC_DAMx_SRPN_POS                                          RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_DAMx_SRPN_LEN                                          RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_DAMx_SRE (rw) */
#define RBA_REG_SRC_DAMx_SRE_POS                                           RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_DAMx_SRE_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DAMx_TOS (rw) */
#define RBA_REG_SRC_DAMx_TOS_POS                                           RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_DAMx_TOS_LEN                                           RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_DAMx_ECC (rwh) */
#define RBA_REG_SRC_DAMx_ECC_POS                                           RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_DAMx_ECC_LEN                                           RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_DAMx_SRR (rh) */
#define RBA_REG_SRC_DAMx_SRR_POS                                           RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_DAMx_SRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DAMx_CLRR (w) */
#define RBA_REG_SRC_DAMx_CLRR_POS                                          RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_DAMx_CLRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DAMx_SETR (w) */
#define RBA_REG_SRC_DAMx_SETR_POS                                          RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_DAMx_SETR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DAMx_IOV (rh) */
#define RBA_REG_SRC_DAMx_IOV_POS                                           RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_DAMx_IOV_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DAMx_IOVCLR (w) */
#define RBA_REG_SRC_DAMx_IOVCLR_POS                                        RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_DAMx_IOVCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DAMx_SWS (rh) */
#define RBA_REG_SRC_DAMx_SWS_POS                                           RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_DAMx_SWS_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DAMx_SWSCLR (w) */
#define RBA_REG_SRC_DAMx_SWSCLR_POS                                        RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_DAMx_SWSCLR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_DAMx_BUSY (rh) */
#define RBA_REG_SRC_DAMx_BUSY_POS                                          RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_DAMx_BUSY_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMI_SRPN (rw) */
#define RBA_REG_SRC_CIFMI_SRPN_POS                                         RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_CIFMI_SRPN_LEN                                         RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_CIFMI_SRE (rw) */
#define RBA_REG_SRC_CIFMI_SRE_POS                                          RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_CIFMI_SRE_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMI_TOS (rw) */
#define RBA_REG_SRC_CIFMI_TOS_POS                                          RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_CIFMI_TOS_LEN                                          RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_CIFMI_ECC (rwh) */
#define RBA_REG_SRC_CIFMI_ECC_POS                                          RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_CIFMI_ECC_LEN                                          RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_CIFMI_SRR (rh) */
#define RBA_REG_SRC_CIFMI_SRR_POS                                          RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_CIFMI_SRR_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMI_CLRR (w) */
#define RBA_REG_SRC_CIFMI_CLRR_POS                                         RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CIFMI_CLRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMI_SETR (w) */
#define RBA_REG_SRC_CIFMI_SETR_POS                                         RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_CIFMI_SETR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMI_IOV (rh) */
#define RBA_REG_SRC_CIFMI_IOV_POS                                          RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_CIFMI_IOV_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMI_IOVCLR (w) */
#define RBA_REG_SRC_CIFMI_IOVCLR_POS                                       RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_CIFMI_IOVCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMI_SWS (rh) */
#define RBA_REG_SRC_CIFMI_SWS_POS                                          RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_CIFMI_SWS_LEN                                          RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMI_SWSCLR (w) */
#define RBA_REG_SRC_CIFMI_SWSCLR_POS                                       RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_CIFMI_SWSCLR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMI_BUSY (rh) */
#define RBA_REG_SRC_CIFMI_BUSY_POS                                         RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_CIFMI_BUSY_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMIEP_SRPN (rw) */
#define RBA_REG_SRC_CIFMIEP_SRPN_POS                                       RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_CIFMIEP_SRPN_LEN                                       RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_CIFMIEP_SRE (rw) */
#define RBA_REG_SRC_CIFMIEP_SRE_POS                                        RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_CIFMIEP_SRE_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMIEP_TOS (rw) */
#define RBA_REG_SRC_CIFMIEP_TOS_POS                                        RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_CIFMIEP_TOS_LEN                                        RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_CIFMIEP_ECC (rwh) */
#define RBA_REG_SRC_CIFMIEP_ECC_POS                                        RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_CIFMIEP_ECC_LEN                                        RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_CIFMIEP_SRR (rh) */
#define RBA_REG_SRC_CIFMIEP_SRR_POS                                        RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_CIFMIEP_SRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMIEP_CLRR (w) */
#define RBA_REG_SRC_CIFMIEP_CLRR_POS                                       RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CIFMIEP_CLRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMIEP_SETR (w) */
#define RBA_REG_SRC_CIFMIEP_SETR_POS                                       RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_CIFMIEP_SETR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMIEP_IOV (rh) */
#define RBA_REG_SRC_CIFMIEP_IOV_POS                                        RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_CIFMIEP_IOV_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMIEP_IOVCLR (w) */
#define RBA_REG_SRC_CIFMIEP_IOVCLR_POS                                     RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_CIFMIEP_IOVCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMIEP_SWS (rh) */
#define RBA_REG_SRC_CIFMIEP_SWS_POS                                        RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_CIFMIEP_SWS_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMIEP_SWSCLR (w) */
#define RBA_REG_SRC_CIFMIEP_SWSCLR_POS                                     RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_CIFMIEP_SWSCLR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMIEP_BUSY (rh) */
#define RBA_REG_SRC_CIFMIEP_BUSY_POS                                       RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_CIFMIEP_BUSY_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFISP_SRPN (rw) */
#define RBA_REG_SRC_CIFISP_SRPN_POS                                        RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_CIFISP_SRPN_LEN                                        RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_CIFISP_SRE (rw) */
#define RBA_REG_SRC_CIFISP_SRE_POS                                         RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_CIFISP_SRE_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFISP_TOS (rw) */
#define RBA_REG_SRC_CIFISP_TOS_POS                                         RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_CIFISP_TOS_LEN                                         RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_CIFISP_ECC (rwh) */
#define RBA_REG_SRC_CIFISP_ECC_POS                                         RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_CIFISP_ECC_LEN                                         RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_CIFISP_SRR (rh) */
#define RBA_REG_SRC_CIFISP_SRR_POS                                         RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_CIFISP_SRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFISP_CLRR (w) */
#define RBA_REG_SRC_CIFISP_CLRR_POS                                        RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CIFISP_CLRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFISP_SETR (w) */
#define RBA_REG_SRC_CIFISP_SETR_POS                                        RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_CIFISP_SETR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFISP_IOV (rh) */
#define RBA_REG_SRC_CIFISP_IOV_POS                                         RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_CIFISP_IOV_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFISP_IOVCLR (w) */
#define RBA_REG_SRC_CIFISP_IOVCLR_POS                                      RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_CIFISP_IOVCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFISP_SWS (rh) */
#define RBA_REG_SRC_CIFISP_SWS_POS                                         RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_CIFISP_SWS_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFISP_SWSCLR (w) */
#define RBA_REG_SRC_CIFISP_SWSCLR_POS                                      RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_CIFISP_SWSCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFISP_BUSY (rh) */
#define RBA_REG_SRC_CIFISP_BUSY_POS                                        RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_CIFISP_BUSY_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMJPEG_SRPN (rw) */
#define RBA_REG_SRC_CIFMJPEG_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_CIFMJPEG_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_CIFMJPEG_SRE (rw) */
#define RBA_REG_SRC_CIFMJPEG_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_CIFMJPEG_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMJPEG_TOS (rw) */
#define RBA_REG_SRC_CIFMJPEG_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_CIFMJPEG_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_CIFMJPEG_ECC (rwh) */
#define RBA_REG_SRC_CIFMJPEG_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_CIFMJPEG_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_CIFMJPEG_SRR (rh) */
#define RBA_REG_SRC_CIFMJPEG_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_CIFMJPEG_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMJPEG_CLRR (w) */
#define RBA_REG_SRC_CIFMJPEG_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CIFMJPEG_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMJPEG_SETR (w) */
#define RBA_REG_SRC_CIFMJPEG_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_CIFMJPEG_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMJPEG_IOV (rh) */
#define RBA_REG_SRC_CIFMJPEG_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_CIFMJPEG_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMJPEG_IOVCLR (w) */
#define RBA_REG_SRC_CIFMJPEG_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_CIFMJPEG_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMJPEG_SWS (rh) */
#define RBA_REG_SRC_CIFMJPEG_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_CIFMJPEG_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMJPEG_SWSCLR (w) */
#define RBA_REG_SRC_CIFMJPEG_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_CIFMJPEG_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_CIFMJPEG_BUSY (rh) */
#define RBA_REG_SRC_CIFMJPEG_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_CIFMJPEG_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_LMU_SRPN (rw) */
#define RBA_REG_SRC_LMU_SRPN_POS                                           RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_LMU_SRPN_LEN                                           RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_LMU_SRE (rw) */
#define RBA_REG_SRC_LMU_SRE_POS                                            RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_LMU_SRE_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_LMU_TOS (rw) */
#define RBA_REG_SRC_LMU_TOS_POS                                            RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_LMU_TOS_LEN                                            RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_LMU_ECC (rwh) */
#define RBA_REG_SRC_LMU_ECC_POS                                            RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_LMU_ECC_LEN                                            RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_LMU_SRR (rh) */
#define RBA_REG_SRC_LMU_SRR_POS                                            RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_LMU_SRR_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_LMU_CLRR (w) */
#define RBA_REG_SRC_LMU_CLRR_POS                                           RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_LMU_CLRR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_LMU_SETR (w) */
#define RBA_REG_SRC_LMU_SETR_POS                                           RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_LMU_SETR_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_LMU_IOV (rh) */
#define RBA_REG_SRC_LMU_IOV_POS                                            RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_LMU_IOV_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_LMU_IOVCLR (w) */
#define RBA_REG_SRC_LMU_IOVCLR_POS                                         RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_LMU_IOVCLR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_LMU_SWS (rh) */
#define RBA_REG_SRC_LMU_SWS_POS                                            RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_LMU_SWS_LEN                                            RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_LMU_SWSCLR (w) */
#define RBA_REG_SRC_LMU_SWSCLR_POS                                         RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_LMU_SWSCLR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_LMU_BUSY (rh) */
#define RBA_REG_SRC_LMU_BUSY_POS                                           RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_LMU_BUSY_LEN                                           RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPSRxy_SRPN (rw) */
#define RBA_REG_SRC_GPSRxy_SRPN_POS                                        RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GPSRxy_SRPN_LEN                                        RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GPSRxy_SRE (rw) */
#define RBA_REG_SRC_GPSRxy_SRE_POS                                         RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GPSRxy_SRE_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPSRxy_TOS (rw) */
#define RBA_REG_SRC_GPSRxy_TOS_POS                                         RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GPSRxy_TOS_LEN                                         RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GPSRxy_ECC (rwh) */
#define RBA_REG_SRC_GPSRxy_ECC_POS                                         RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GPSRxy_ECC_LEN                                         RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GPSRxy_SRR (rh) */
#define RBA_REG_SRC_GPSRxy_SRR_POS                                         RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GPSRxy_SRR_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPSRxy_CLRR (w) */
#define RBA_REG_SRC_GPSRxy_CLRR_POS                                        RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GPSRxy_CLRR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPSRxy_SETR (w) */
#define RBA_REG_SRC_GPSRxy_SETR_POS                                        RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GPSRxy_SETR_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPSRxy_IOV (rh) */
#define RBA_REG_SRC_GPSRxy_IOV_POS                                         RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GPSRxy_IOV_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPSRxy_IOVCLR (w) */
#define RBA_REG_SRC_GPSRxy_IOVCLR_POS                                      RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GPSRxy_IOVCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPSRxy_SWS (rh) */
#define RBA_REG_SRC_GPSRxy_SWS_POS                                         RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GPSRxy_SWS_LEN                                         RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPSRxy_SWSCLR (w) */
#define RBA_REG_SRC_GPSRxy_SWSCLR_POS                                      RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GPSRxy_SWSCLR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GPSRxy_BUSY (rh) */
#define RBA_REG_SRC_GPSRxy_BUSY_POS                                        RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GPSRxy_BUSY_LEN                                        RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMAEIIRQ_SRPN (rw) */
#define RBA_REG_SRC_GTMAEIIRQ_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMAEIIRQ_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMAEIIRQ_SRE (rw) */
#define RBA_REG_SRC_GTMAEIIRQ_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMAEIIRQ_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMAEIIRQ_TOS (rw) */
#define RBA_REG_SRC_GTMAEIIRQ_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMAEIIRQ_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMAEIIRQ_ECC (rwh) */
#define RBA_REG_SRC_GTMAEIIRQ_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMAEIIRQ_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMAEIIRQ_SRR (rh) */
#define RBA_REG_SRC_GTMAEIIRQ_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMAEIIRQ_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMAEIIRQ_CLRR (w) */
#define RBA_REG_SRC_GTMAEIIRQ_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMAEIIRQ_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMAEIIRQ_SETR (w) */
#define RBA_REG_SRC_GTMAEIIRQ_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMAEIIRQ_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMAEIIRQ_IOV (rh) */
#define RBA_REG_SRC_GTMAEIIRQ_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMAEIIRQ_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMAEIIRQ_IOVCLR (w) */
#define RBA_REG_SRC_GTMAEIIRQ_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMAEIIRQ_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMAEIIRQ_SWS (rh) */
#define RBA_REG_SRC_GTMAEIIRQ_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMAEIIRQ_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMAEIIRQ_SWSCLR (w) */
#define RBA_REG_SRC_GTMAEIIRQ_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMAEIIRQ_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMAEIIRQ_BUSY (rh) */
#define RBA_REG_SRC_GTMAEIIRQ_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMAEIIRQ_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMARUIRQy_SRPN (rw) */
#define RBA_REG_SRC_GTMARUIRQy_SRPN_POS                                    RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMARUIRQy_SRPN_LEN                                    RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMARUIRQy_SRE (rw) */
#define RBA_REG_SRC_GTMARUIRQy_SRE_POS                                     RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMARUIRQy_SRE_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMARUIRQy_TOS (rw) */
#define RBA_REG_SRC_GTMARUIRQy_TOS_POS                                     RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMARUIRQy_TOS_LEN                                     RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMARUIRQy_ECC (rwh) */
#define RBA_REG_SRC_GTMARUIRQy_ECC_POS                                     RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMARUIRQy_ECC_LEN                                     RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMARUIRQy_SRR (rh) */
#define RBA_REG_SRC_GTMARUIRQy_SRR_POS                                     RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMARUIRQy_SRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMARUIRQy_CLRR (w) */
#define RBA_REG_SRC_GTMARUIRQy_CLRR_POS                                    RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMARUIRQy_CLRR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMARUIRQy_SETR (w) */
#define RBA_REG_SRC_GTMARUIRQy_SETR_POS                                    RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMARUIRQy_SETR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMARUIRQy_IOV (rh) */
#define RBA_REG_SRC_GTMARUIRQy_IOV_POS                                     RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMARUIRQy_IOV_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMARUIRQy_IOVCLR (w) */
#define RBA_REG_SRC_GTMARUIRQy_IOVCLR_POS                                  RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMARUIRQy_IOVCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMARUIRQy_SWS (rh) */
#define RBA_REG_SRC_GTMARUIRQy_SWS_POS                                     RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMARUIRQy_SWS_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMARUIRQy_SWSCLR (w) */
#define RBA_REG_SRC_GTMARUIRQy_SWSCLR_POS                                  RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMARUIRQy_SWSCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMARUIRQy_BUSY (rh) */
#define RBA_REG_SRC_GTMARUIRQy_BUSY_POS                                    RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMARUIRQy_BUSY_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMBRCIRQ_SRPN (rw) */
#define RBA_REG_SRC_GTMBRCIRQ_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMBRCIRQ_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMBRCIRQ_SRE (rw) */
#define RBA_REG_SRC_GTMBRCIRQ_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMBRCIRQ_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMBRCIRQ_TOS (rw) */
#define RBA_REG_SRC_GTMBRCIRQ_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMBRCIRQ_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMBRCIRQ_ECC (rwh) */
#define RBA_REG_SRC_GTMBRCIRQ_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMBRCIRQ_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMBRCIRQ_SRR (rh) */
#define RBA_REG_SRC_GTMBRCIRQ_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMBRCIRQ_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMBRCIRQ_CLRR (w) */
#define RBA_REG_SRC_GTMBRCIRQ_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMBRCIRQ_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMBRCIRQ_SETR (w) */
#define RBA_REG_SRC_GTMBRCIRQ_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMBRCIRQ_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMBRCIRQ_IOV (rh) */
#define RBA_REG_SRC_GTMBRCIRQ_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMBRCIRQ_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMBRCIRQ_IOVCLR (w) */
#define RBA_REG_SRC_GTMBRCIRQ_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMBRCIRQ_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMBRCIRQ_SWS (rh) */
#define RBA_REG_SRC_GTMBRCIRQ_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMBRCIRQ_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMBRCIRQ_SWSCLR (w) */
#define RBA_REG_SRC_GTMBRCIRQ_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMBRCIRQ_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMBRCIRQ_BUSY (rh) */
#define RBA_REG_SRC_GTMBRCIRQ_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMBRCIRQ_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMCMPIRQ_SRPN (rw) */
#define RBA_REG_SRC_GTMCMPIRQ_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMCMPIRQ_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMCMPIRQ_SRE (rw) */
#define RBA_REG_SRC_GTMCMPIRQ_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMCMPIRQ_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMCMPIRQ_TOS (rw) */
#define RBA_REG_SRC_GTMCMPIRQ_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMCMPIRQ_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMCMPIRQ_ECC (rwh) */
#define RBA_REG_SRC_GTMCMPIRQ_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMCMPIRQ_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMCMPIRQ_SRR (rh) */
#define RBA_REG_SRC_GTMCMPIRQ_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMCMPIRQ_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMCMPIRQ_CLRR (w) */
#define RBA_REG_SRC_GTMCMPIRQ_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMCMPIRQ_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMCMPIRQ_SETR (w) */
#define RBA_REG_SRC_GTMCMPIRQ_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMCMPIRQ_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMCMPIRQ_IOV (rh) */
#define RBA_REG_SRC_GTMCMPIRQ_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMCMPIRQ_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMCMPIRQ_IOVCLR (w) */
#define RBA_REG_SRC_GTMCMPIRQ_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMCMPIRQ_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMCMPIRQ_SWS (rh) */
#define RBA_REG_SRC_GTMCMPIRQ_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMCMPIRQ_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMCMPIRQ_SWSCLR (w) */
#define RBA_REG_SRC_GTMCMPIRQ_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMCMPIRQ_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMCMPIRQ_BUSY (rh) */
#define RBA_REG_SRC_GTMCMPIRQ_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMCMPIRQ_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMSPExIRQ_SRPN (rw) */
#define RBA_REG_SRC_GTMSPExIRQ_SRPN_POS                                    RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMSPExIRQ_SRPN_LEN                                    RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMSPExIRQ_SRE (rw) */
#define RBA_REG_SRC_GTMSPExIRQ_SRE_POS                                     RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMSPExIRQ_SRE_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMSPExIRQ_TOS (rw) */
#define RBA_REG_SRC_GTMSPExIRQ_TOS_POS                                     RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMSPExIRQ_TOS_LEN                                     RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMSPExIRQ_ECC (rwh) */
#define RBA_REG_SRC_GTMSPExIRQ_ECC_POS                                     RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMSPExIRQ_ECC_LEN                                     RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMSPExIRQ_SRR (rh) */
#define RBA_REG_SRC_GTMSPExIRQ_SRR_POS                                     RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMSPExIRQ_SRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMSPExIRQ_CLRR (w) */
#define RBA_REG_SRC_GTMSPExIRQ_CLRR_POS                                    RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMSPExIRQ_CLRR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMSPExIRQ_SETR (w) */
#define RBA_REG_SRC_GTMSPExIRQ_SETR_POS                                    RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMSPExIRQ_SETR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMSPExIRQ_IOV (rh) */
#define RBA_REG_SRC_GTMSPExIRQ_IOV_POS                                     RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMSPExIRQ_IOV_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMSPExIRQ_IOVCLR (w) */
#define RBA_REG_SRC_GTMSPExIRQ_IOVCLR_POS                                  RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMSPExIRQ_IOVCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMSPExIRQ_SWS (rh) */
#define RBA_REG_SRC_GTMSPExIRQ_SWS_POS                                     RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMSPExIRQ_SWS_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMSPExIRQ_SWSCLR (w) */
#define RBA_REG_SRC_GTMSPExIRQ_SWSCLR_POS                                  RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMSPExIRQ_SWSCLR_LEN                                  RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMSPExIRQ_BUSY (rh) */
#define RBA_REG_SRC_GTMSPExIRQ_BUSY_POS                                    RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMSPExIRQ_BUSY_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMPSM0x_SRPN (rw) */
#define RBA_REG_SRC_GTMPSM0x_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMPSM0x_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMPSM0x_SRE (rw) */
#define RBA_REG_SRC_GTMPSM0x_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMPSM0x_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMPSM0x_TOS (rw) */
#define RBA_REG_SRC_GTMPSM0x_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMPSM0x_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMPSM0x_ECC (rwh) */
#define RBA_REG_SRC_GTMPSM0x_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMPSM0x_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMPSM0x_SRR (rh) */
#define RBA_REG_SRC_GTMPSM0x_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMPSM0x_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMPSM0x_CLRR (w) */
#define RBA_REG_SRC_GTMPSM0x_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMPSM0x_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMPSM0x_SETR (w) */
#define RBA_REG_SRC_GTMPSM0x_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMPSM0x_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMPSM0x_IOV (rh) */
#define RBA_REG_SRC_GTMPSM0x_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMPSM0x_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMPSM0x_IOVCLR (w) */
#define RBA_REG_SRC_GTMPSM0x_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMPSM0x_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMPSM0x_SWS (rh) */
#define RBA_REG_SRC_GTMPSM0x_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMPSM0x_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMPSM0x_SWSCLR (w) */
#define RBA_REG_SRC_GTMPSM0x_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMPSM0x_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMPSM0x_BUSY (rh) */
#define RBA_REG_SRC_GTMPSM0x_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMPSM0x_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMDPLLx_SRPN (rw) */
#define RBA_REG_SRC_GTMDPLLx_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMDPLLx_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMDPLLx_SRE (rw) */
#define RBA_REG_SRC_GTMDPLLx_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMDPLLx_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMDPLLx_TOS (rw) */
#define RBA_REG_SRC_GTMDPLLx_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMDPLLx_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMDPLLx_ECC (rwh) */
#define RBA_REG_SRC_GTMDPLLx_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMDPLLx_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMDPLLx_SRR (rh) */
#define RBA_REG_SRC_GTMDPLLx_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMDPLLx_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMDPLLx_CLRR (w) */
#define RBA_REG_SRC_GTMDPLLx_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMDPLLx_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMDPLLx_SETR (w) */
#define RBA_REG_SRC_GTMDPLLx_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMDPLLx_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMDPLLx_IOV (rh) */
#define RBA_REG_SRC_GTMDPLLx_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMDPLLx_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMDPLLx_IOVCLR (w) */
#define RBA_REG_SRC_GTMDPLLx_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMDPLLx_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMDPLLx_SWS (rh) */
#define RBA_REG_SRC_GTMDPLLx_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMDPLLx_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMDPLLx_SWSCLR (w) */
#define RBA_REG_SRC_GTMDPLLx_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMDPLLx_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMDPLLx_BUSY (rh) */
#define RBA_REG_SRC_GTMDPLLx_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMDPLLx_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTIMxy_SRPN (rw) */
#define RBA_REG_SRC_GTMTIMxy_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMTIMxy_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMTIMxy_SRE (rw) */
#define RBA_REG_SRC_GTMTIMxy_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMTIMxy_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTIMxy_TOS (rw) */
#define RBA_REG_SRC_GTMTIMxy_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMTIMxy_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMTIMxy_ECC (rwh) */
#define RBA_REG_SRC_GTMTIMxy_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMTIMxy_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMTIMxy_SRR (rh) */
#define RBA_REG_SRC_GTMTIMxy_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMTIMxy_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTIMxy_CLRR (w) */
#define RBA_REG_SRC_GTMTIMxy_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMTIMxy_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTIMxy_SETR (w) */
#define RBA_REG_SRC_GTMTIMxy_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMTIMxy_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTIMxy_IOV (rh) */
#define RBA_REG_SRC_GTMTIMxy_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMTIMxy_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTIMxy_IOVCLR (w) */
#define RBA_REG_SRC_GTMTIMxy_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMTIMxy_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTIMxy_SWS (rh) */
#define RBA_REG_SRC_GTMTIMxy_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMTIMxy_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTIMxy_SWSCLR (w) */
#define RBA_REG_SRC_GTMTIMxy_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMTIMxy_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTIMxy_BUSY (rh) */
#define RBA_REG_SRC_GTMTIMxy_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMTIMxy_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCS0xy_SRPN (rw) */
#define RBA_REG_SRC_GTMMCS0xy_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMMCS0xy_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMMCS0xy_SRE (rw) */
#define RBA_REG_SRC_GTMMCS0xy_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMMCS0xy_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCS0xy_TOS (rw) */
#define RBA_REG_SRC_GTMMCS0xy_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMMCS0xy_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMMCS0xy_ECC (rwh) */
#define RBA_REG_SRC_GTMMCS0xy_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMMCS0xy_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMMCS0xy_SRR (rh) */
#define RBA_REG_SRC_GTMMCS0xy_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMMCS0xy_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCS0xy_CLRR (w) */
#define RBA_REG_SRC_GTMMCS0xy_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMMCS0xy_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCS0xy_SETR (w) */
#define RBA_REG_SRC_GTMMCS0xy_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMMCS0xy_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCS0xy_IOV (rh) */
#define RBA_REG_SRC_GTMMCS0xy_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMMCS0xy_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCS0xy_IOVCLR (w) */
#define RBA_REG_SRC_GTMMCS0xy_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMMCS0xy_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCS0xy_SWS (rh) */
#define RBA_REG_SRC_GTMMCS0xy_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMMCS0xy_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCS0xy_SWSCLR (w) */
#define RBA_REG_SRC_GTMMCS0xy_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMMCS0xy_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCS0xy_BUSY (rh) */
#define RBA_REG_SRC_GTMMCS0xy_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMMCS0xy_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTOMxy_SRPN (rw) */
#define RBA_REG_SRC_GTMTOMxy_SRPN_POS                                      RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMTOMxy_SRPN_LEN                                      RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMTOMxy_SRE (rw) */
#define RBA_REG_SRC_GTMTOMxy_SRE_POS                                       RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMTOMxy_SRE_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTOMxy_TOS (rw) */
#define RBA_REG_SRC_GTMTOMxy_TOS_POS                                       RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMTOMxy_TOS_LEN                                       RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMTOMxy_ECC (rwh) */
#define RBA_REG_SRC_GTMTOMxy_ECC_POS                                       RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMTOMxy_ECC_LEN                                       RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMTOMxy_SRR (rh) */
#define RBA_REG_SRC_GTMTOMxy_SRR_POS                                       RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMTOMxy_SRR_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTOMxy_CLRR (w) */
#define RBA_REG_SRC_GTMTOMxy_CLRR_POS                                      RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMTOMxy_CLRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTOMxy_SETR (w) */
#define RBA_REG_SRC_GTMTOMxy_SETR_POS                                      RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMTOMxy_SETR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTOMxy_IOV (rh) */
#define RBA_REG_SRC_GTMTOMxy_IOV_POS                                       RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMTOMxy_IOV_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTOMxy_IOVCLR (w) */
#define RBA_REG_SRC_GTMTOMxy_IOVCLR_POS                                    RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMTOMxy_IOVCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTOMxy_SWS (rh) */
#define RBA_REG_SRC_GTMTOMxy_SWS_POS                                       RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMTOMxy_SWS_LEN                                       RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTOMxy_SWSCLR (w) */
#define RBA_REG_SRC_GTMTOMxy_SWSCLR_POS                                    RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMTOMxy_SWSCLR_LEN                                    RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMTOMxy_BUSY (rh) */
#define RBA_REG_SRC_GTMTOMxy_BUSY_POS                                      RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMTOMxy_BUSY_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMATOMxy_SRPN (rw) */
#define RBA_REG_SRC_GTMATOMxy_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMATOMxy_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMATOMxy_SRE (rw) */
#define RBA_REG_SRC_GTMATOMxy_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMATOMxy_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMATOMxy_TOS (rw) */
#define RBA_REG_SRC_GTMATOMxy_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMATOMxy_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMATOMxy_ECC (rwh) */
#define RBA_REG_SRC_GTMATOMxy_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMATOMxy_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMATOMxy_SRR (rh) */
#define RBA_REG_SRC_GTMATOMxy_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMATOMxy_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMATOMxy_CLRR (w) */
#define RBA_REG_SRC_GTMATOMxy_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMATOMxy_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMATOMxy_SETR (w) */
#define RBA_REG_SRC_GTMATOMxy_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMATOMxy_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMATOMxy_IOV (rh) */
#define RBA_REG_SRC_GTMATOMxy_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMATOMxy_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMATOMxy_IOVCLR (w) */
#define RBA_REG_SRC_GTMATOMxy_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMATOMxy_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMATOMxy_SWS (rh) */
#define RBA_REG_SRC_GTMATOMxy_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMATOMxy_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMATOMxy_SWSCLR (w) */
#define RBA_REG_SRC_GTMATOMxy_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMATOMxy_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMATOMxy_BUSY (rh) */
#define RBA_REG_SRC_GTMATOMxy_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMATOMxy_BUSY_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCSWxy_SRPN (rw) */
#define RBA_REG_SRC_GTMMCSWxy_SRPN_POS                                     RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_GTMMCSWxy_SRPN_LEN                                     RBA_REG_SRC_UL(8)

/* RBA_REG_SRC_GTMMCSWxy_SRE (rw) */
#define RBA_REG_SRC_GTMMCSWxy_SRE_POS                                      RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_GTMMCSWxy_SRE_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCSWxy_TOS (rw) */
#define RBA_REG_SRC_GTMMCSWxy_TOS_POS                                      RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_GTMMCSWxy_TOS_LEN                                      RBA_REG_SRC_UL(3)

/* RBA_REG_SRC_GTMMCSWxy_ECC (rwh) */
#define RBA_REG_SRC_GTMMCSWxy_ECC_POS                                      RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_GTMMCSWxy_ECC_LEN                                      RBA_REG_SRC_UL(6)

/* RBA_REG_SRC_GTMMCSWxy_SRR (rh) */
#define RBA_REG_SRC_GTMMCSWxy_SRR_POS                                      RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_GTMMCSWxy_SRR_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCSWxy_CLRR (w) */
#define RBA_REG_SRC_GTMMCSWxy_CLRR_POS                                     RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_GTMMCSWxy_CLRR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCSWxy_SETR (w) */
#define RBA_REG_SRC_GTMMCSWxy_SETR_POS                                     RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_GTMMCSWxy_SETR_LEN                                     RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCSWxy_IOV (rh) */
#define RBA_REG_SRC_GTMMCSWxy_IOV_POS                                      RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_GTMMCSWxy_IOV_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCSWxy_IOVCLR (w) */
#define RBA_REG_SRC_GTMMCSWxy_IOVCLR_POS                                   RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_GTMMCSWxy_IOVCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCSWxy_SWS (rh) */
#define RBA_REG_SRC_GTMMCSWxy_SWS_POS                                      RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_GTMMCSWxy_SWS_LEN                                      RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCSWxy_SWSCLR (w) */
#define RBA_REG_SRC_GTMMCSWxy_SWSCLR_POS                                   RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_GTMMCSWxy_SWSCLR_LEN                                   RBA_REG_SRC_UL(1)

/* RBA_REG_SRC_GTMMCSWxy_BUSY (rh) */
#define RBA_REG_SRC_GTMMCSWxy_BUSY_POS                                     RBA_REG_SRC_UL(31)
#define RBA_REG_SRC_GTMMCSWxy_BUSY_LEN                                     RBA_REG_SRC_UL(1)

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
