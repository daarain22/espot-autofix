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

 #ifndef RBA_SRC_IFX_DEV4B_H
 #define RBA_SRC_IFX_DEV4B_H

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
    volatile uint32 SR0;
    volatile uint32 SR1;
    volatile uint32 SR2;
    volatile uint32 SR3;
    volatile uint32 SR4;
} rba_Reg_SRC_Msc_Srvreq_tst;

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
    volatile uint32         AEIIRQ;
    volatile uint32         ARUIRQ[3];
    volatile uint32         RESERVED0[1];
    volatile uint32         BRCIRQ;
    volatile uint32         CMPIRQ;
    rba_Reg_SRC_Spe_tst            SPE[4];
    volatile uint32         PSM[2][8];
    volatile uint32         RESERVED1[14];
    rba_Reg_SRC_Dpll_tst           DPLL;
    volatile uint32         RESERVED2[24];
    volatile uint32         GTMERR;
    volatile uint32         RESERVED3[3];
    volatile uint32         TIM[6][8];
    volatile uint32         RESERVED4[80];
    volatile uint32         MCS[6][8];
    volatile uint32         RESERVED5[80];
    volatile uint32         TOM[5][8];
    volatile uint32         RESERVED6[88];
    volatile uint32         ATOM[9][4];
    volatile uint32         RESERVED7[76];
    volatile uint32         MCSW0[6];
    volatile uint32         RESERVED8[10];
    volatile uint32         MCSW1[6];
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
 *              Register definitions for peripheral module SRC on TC29x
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
    rba_Reg_SRC_Qspi_TxRx_tst      QSPI[6];
    volatile uint32 RESERVED6[28];                                   //[0xF0038220...0xF003828F] : reserved space
    volatile uint32 HSCT;                                            //[0xF0038290] : HSCT Service Request
    volatile uint32 RESERVED7[3];                                    //[0xF0038294...0xF003829F] : reserved space
    rba_Reg_SRC_Hssl_tst           HSSL[4];
    volatile uint32 HSSLEXI;                                         //[0xF00382E0] : Exception Service Request
    volatile uint32 RESERVED8[7];                                    //[0xF00382E4...0xF00382FF] : reserved space
    rba_Reg_SRC_I2c_tst            I2C[2];
    volatile uint32 RESERVED9[8];                                    //[0xF0038330...0xF003834F] : reserved space
    volatile uint32 SENT[15];                                        //[0xF0038350...0xF0038388] : SENT TRIG0 Service Request
    volatile uint32 RESERVED10[21];                                  //[0xF003838C...0xF00383DF] : reserved space
    rba_Reg_SRC_Msc_Srvreq_tst     MSC[3];
    volatile uint32 RESERVED11[1];                                   //[0xF003841C...0xF003841F] : reserved space
    rba_Reg_SRC_Srvreq_tst         CCU6[2];
    volatile uint32 RESERVED12[8];                                   //[0xF0038440...0xF003845F] : reserved space
    rba_Reg_SRC_Gpt12_tst          GPT12[1];
    volatile uint32 RESERVED13[6];                                   //[0xF0038478...0xF003848F] : reserved space
    rba_Reg_SRC_Stm_tst            STM[3];
    volatile uint32 RESERVED14[2];                                   //[0xF00384A8...0xF00384AF] : reserved space
    volatile uint32 FCE;                                             //[0xF00384B0] : FCE Error Service Request
    volatile uint32 RESERVED15[15];                                  //[0xF00384B4...0xF00384EF] : reserved space
    volatile uint32 DMAERR;                                          //[0xF00384F0] : DMA Error Service Request
    volatile uint32 RESERVED16[3];                                   //[0xF00384F4...0xF00384FF] : reserved space
    volatile uint32 DMACH[128];                                      //[0xF0038500...0xF00386FC] : DMA Channel 0 Service Request
    volatile uint32 RESERVED17[124];                                 //[0xF0038700...0xF00388EF] : reserved space
    volatile uint32 ETH;                                             //[0xF00388F0] : Ethernet Service Request
    volatile uint32 RESERVED18[3];                                   //[0xF00388F4...0xF00388FF] : reserved space
    volatile uint32 CANINT[16];                                      //[0xF0038900...0xF003893C] : MULTICAN+ Service Request 0
    volatile uint32 CANRINT[8];                                      //[0xF0038940...0xF003895C] : MULTICANr+ Service Request 0
    volatile uint32 RESERVED19[8];                                   //[0xF0038960...0xF003897F] : reserved space
    rba_Reg_SRC_Srvreq_tst         VADCG[11];
    volatile uint32 RESERVED20[28];                                  //[0xF0038A30...0xF0038A9F] : reserved space
    rba_Reg_SRC_Srvreq_tst         VADCCG[2];
    volatile uint32 RESERVED21[36];                                  //[0xF0038AC0...0xF0038B4F] : reserved space
    rba_Reg_SRC_Dsadc_Srv_tst      DSADCSRM[10];
    volatile uint32 RESERVED22[16];                                  //[0xF0038BA0...0xF0038BDF] : reserved space
    rba_Reg_SRC_Eray_tst           ERAY[2];
    volatile uint32 PMU[2];                                          //[0xF0038C30...0xF0038C34] : PMU 0 Service Request 0
    volatile uint32 RESERVED23[34];                                  //[0xF0038C38...0xF0038CBF] : reserved space
    volatile uint32 HSM[2];                                          //[0xF0038CC0...0xF0038CC4] : HSM Service Request 0
    volatile uint32 RESERVED24[2];                                   //[0xF0038CC8...0xF0038CCF] : reserved space
    volatile uint32 SCUDTS;                                          //[0xF0038CD0] : SCU DTS Busy Service Request
    volatile uint32 SCUERU[4];                                       //[0xF0038CD4...0xF0038CE0] : SCU ERU Service Request 0
    volatile uint32 RESERVED25[11];                                  //[0xF0038CE4...0xF0038D0F] : reserved space
    volatile uint32 SMU[3];                                          //[0xF0038D10...0xF0038D18] : SMU Service Request 0
    volatile uint32 RESERVED26[5];                                   //[0xF0038D1C...0xF0038D2F] : reserved space
    volatile uint32             PSI5[8];                             //[0xF0038D30...0xF0038D4C] : PSI5 Service Request
    volatile uint32 RESERVED27[8];                                   //[0xF0038D50...0xF0038D6F] : reserved space
    volatile uint32 DAM[6];                                          //[0xF0038D70...0xF0038D84] : DAM Service Request 0
    volatile uint32 RESERVED28[6];                                   //[0xF0038D88...0xF0038D9F] : reserved space
    volatile uint32 CIFMI;                                           //[0xF0038DA0] : CIF MI Service Request
    volatile uint32 CIFMIEP;                                         //[0xF0038DA4] : CIF MI EP Service Request
    volatile uint32 CIFISP;                                          //[0xF0038DA8] : CIF ISP Service Request
    volatile uint32 CIFMJPEG;                                        //[0xF0038DAC] : CIF MJPEG Service Request
    volatile uint32 RESERVED29[12];                                  //[0xF0038DB0...0xF0038DDF] : reserved space
    volatile uint32 LMU;                                             //[0xF0038DE0] : LMU Service Request
    volatile uint32 RESERVED30[3];                                   //[0xF0038DE4...0xF0038DEF] : reserved space
    volatile uint32 PSI5S[8];                                        //[0xF0038DF0...0xF0038E0C] : PSI5-S Service Request 0
    volatile uint32 RESERVED31[108];                                 //[0xF0038E10...0xF0038FBF] : reserved space
    volatile uint32 FFTDONE;                                         //[0xF0038FC0] : FFT Done Service Request
    volatile uint32 FFTERR;                                          //[0xF0038FC4] : FFT Error Service Request
    volatile uint32 FFTRFS;                                          //[0xF0038FC8] : FFT Ready For Start Service Request
    volatile uint32 RESERVED32[13];                                  //[0xF0038FD0...0xF0038FFF] : reserved space
    volatile uint32 GPSR00;                                          //[0xF0039000] : General Purpose Service Request 00
    volatile uint32 GPSR01;                                          //[0xF0039004] : General Purpose Service Request 01
    volatile uint32 GPSR02;                                          //[0xF0039008] : General Purpose Service Request 02
    volatile uint32 GPSR03;                                          //[0xF003900C] : General Purpose Service Request 03
    volatile uint32 RESERVED33[4];                                   //[0xF0039010...0xF003901F] : reserved space
    volatile uint32 GPSR10;                                          //[0xF0039020] : General Purpose Service Request 10
    volatile uint32 GPSR11;                                          //[0xF0039024] : General Purpose Service Request 11
    volatile uint32 GPSR12;                                          //[0xF0039028] : General Purpose Service Request 12
    volatile uint32 GPSR13;                                          //[0xF003902C] : General Purpose Service Request 13
    volatile uint32 RESERVED34[4];                                   //[0xF0039030...0xF003903F] : reserved space
    volatile uint32 GPSR20;                                          //[0xF0039040] : General Purpose Service Request 20
    volatile uint32 GPSR21;                                          //[0xF0039044] : General Purpose Service Request 21
    volatile uint32 GPSR22;                                          //[0xF0039048] : General Purpose Service Request 22
    volatile uint32 GPSR23;                                          //[0xF003904C] : General Purpose Service Request 23
    volatile uint32 RESERVED35[364];                                 //[0xF0039050...0xF00395FF] : reserved space
    rba_Reg_SRC_Gtm_tst            GTM;
} rba_Reg_SRC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_SRC_tst SRC              RBA_REG_ATTR_MEM_BSS_SECTION;

/* Service Request Priority Number */
#define RBA_REG_SRC_SRPN_MSK        RBA_REG_SRC_UL(0x000000FF)
#define RBA_REG_SRC_SRPN_POS                                               RBA_REG_SRC_UL(0)
#define RBA_REG_SRC_SRPN_LEN                                               RBA_REG_SRC_UL(8)

/* Service Request Enable */
#define RBA_REG_SRC_SRE_MSK         RBA_REG_SRC_UL(0x00000400)
#define RBA_REG_SRC_SRE_POS                                                RBA_REG_SRC_UL(10)
#define RBA_REG_SRC_SRE_LEN                                                RBA_REG_SRC_UL(1)

/* Type of Service */
#define RBA_REG_SRC_TOS_MSK         RBA_REG_SRC_UL(0x00001800)
#define RBA_REG_SRC_TOS_POS                                                RBA_REG_SRC_UL(11)
#define RBA_REG_SRC_TOS_LEN                                                RBA_REG_SRC_UL(2)

/* ECC */
#define RBA_REG_SRC_ECC_MSK         RBA_REG_SRC_UL(0x003F0000)
#define RBA_REG_SRC_ECC_POS                                                RBA_REG_SRC_UL(16)
#define RBA_REG_SRC_ECC_LEN                                                RBA_REG_SRC_UL(6)

/* Service Request Flag */
#define RBA_REG_SRC_SRR_MSK         RBA_REG_SRC_UL(0x01000000)
#define RBA_REG_SRC_SRR_POS                                                RBA_REG_SRC_UL(24)
#define RBA_REG_SRC_SRR_LEN                                                RBA_REG_SRC_UL(1)

/* Clear Service Request Flag */
#define RBA_REG_SRC_CLRR_MSK        RBA_REG_SRC_UL(0x02000000)
#define RBA_REG_SRC_CLRR_POS                                               RBA_REG_SRC_UL(25)
#define RBA_REG_SRC_CLRR_LEN                                               RBA_REG_SRC_UL(1)

/* Set Service Request Flag */
#define RBA_REG_SRC_SETR_MSK        RBA_REG_SRC_UL(0x04000000)
#define RBA_REG_SRC_SETR_POS                                               RBA_REG_SRC_UL(26)
#define RBA_REG_SRC_SETR_LEN                                               RBA_REG_SRC_UL(1)

/* Interrupt Trigger Overflow */
#define RBA_REG_SRC_IOV_MSK         RBA_REG_SRC_UL(0x08000000)
#define RBA_REG_SRC_IOV_POS                                                RBA_REG_SRC_UL(27)
#define RBA_REG_SRC_IOV_LEN                                                RBA_REG_SRC_UL(1)

/* Clear Interrupt Trigger Overflow */
#define RBA_REG_SRC_IOVCLR_MSK      RBA_REG_SRC_UL(0x10000000)
#define RBA_REG_SRC_IOVCLR_POS                                             RBA_REG_SRC_UL(28)
#define RBA_REG_SRC_IOVCLR_LEN                                             RBA_REG_SRC_UL(1)

/* SW Request Sticky Bit */
#define RBA_REG_SRC_SWS_MSK         RBA_REG_SRC_UL(0x20000000)
#define RBA_REG_SRC_SWS_POS                                                RBA_REG_SRC_UL(29)
#define RBA_REG_SRC_SWS_LEN                                                RBA_REG_SRC_UL(1)

/* Clear SW Request Sticky Bit */
#define RBA_REG_SRC_SWSCLR_MSK      RBA_REG_SRC_UL(0x40000000)
#define RBA_REG_SRC_SWSCLR_POS                                             RBA_REG_SRC_UL(30)
#define RBA_REG_SRC_SWSCLR_LEN                                             RBA_REG_SRC_UL(1)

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

/* All other specific macros removed intentionally as all SRC registers are the same and
 * covered by the common user macros above */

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
