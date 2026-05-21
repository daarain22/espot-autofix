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

 #ifndef RBA_ERAY_IFX_DEV3D_H
 #define RBA_ERAY_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_ERAY_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module ERAY on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF001C000] : Clock Control Register
    volatile uint32 CUST1;                                           //[0xF001C004] : Busy and Input Buffer Control Register
    volatile uint32 ID;                                              //[0xF001C008] : Module Identification Register
    volatile uint32 CUST3;                                           //[0xF001C00C] : Customer Interface Timeout Counter
    volatile uint32 TEST1;                                           //[0xF001C010] : Test Register 1
    volatile uint32 TEST2;                                           //[0xF001C014] : Test Register 2
    volatile uint32 RESERVED0[1];                                    //[0xF001C018...0xF001C01B] : reserved space
    volatile uint32 LCK;                                             //[0xF001C01C] : Lock Register
    volatile uint32 EIR;                                             //[0xF001C020] : Error Service Request Register
    volatile uint32 SIR;                                             //[0xF001C024] : Status Service Request Register
    volatile uint32 EILS;                                            //[0xF001C028] : Error Service Request Line Select
    volatile uint32 SILS;                                            //[0xF001C02C] : Status Service Request Line Select
    volatile uint32 EIES;                                            //[0xF001C030] : Error Service Request Enable Set
    volatile uint32 EIER;                                            //[0xF001C034] : Error Service Request Enable Reset
    volatile uint32 SIES;                                            //[0xF001C038] : Status Service Request Enable Set
    volatile uint32 SIER;                                            //[0xF001C03C] : Status Service Request Enable Reset
    volatile uint32 ILE;                                             //[0xF001C040] : Service Request Line Enable
    volatile uint32 T0C;                                             //[0xF001C044] : Timer 0 Configuration
    volatile uint32 T1C;                                             //[0xF001C048] : Timer 1 Configuration
    volatile uint32 STPW1;                                           //[0xF001C04C] : Stop Watch Register 1
    volatile uint32 STPW2;                                           //[0xF001C050] : Stop Watch Register 2
    volatile uint32 RESERVED1[11];                                   //[0xF001C054...0xF001C07F] : reserved space
    volatile uint32 SUCC1;                                           //[0xF001C080] : SUC Configuration Register 1
    volatile uint32 SUCC2;                                           //[0xF001C084] : SUC Configuration Register 2
    volatile uint32 SUCC3;                                           //[0xF001C088] : SUC Configuration Register 3
    volatile uint32 NEMC;                                            //[0xF001C08C] : NEM Configuration Register
    volatile uint32 PRTC1;                                           //[0xF001C090] : PRT Configuration Register 1
    volatile uint32 PRTC2;                                           //[0xF001C094] : PRT Configuration Register 2
    volatile uint32 MHDC;                                            //[0xF001C098] : MHD Configuration Register
    volatile uint32 RESERVED2[1];                                    //[0xF001C09C...0xF001C09F] : reserved space
    volatile uint32 GTUC01;                                          //[0xF001C0A0] : GTU Configuration Register 1
    volatile uint32 GTUC02;                                          //[0xF001C0A4] : GTU Configuration Register 2
    volatile uint32 GTUC03;                                          //[0xF001C0A8] : GTU Configuration Register 3
    volatile uint32 GTUC04;                                          //[0xF001C0AC] : GTU Configuration Register 4
    volatile uint32 GTUC05;                                          //[0xF001C0B0] : GTU Configuration Register 5
    volatile uint32 GTUC06;                                          //[0xF001C0B4] : GTU Configuration Register 6
    volatile uint32 GTUC07;                                          //[0xF001C0B8] : GTU Configuration Register 7
    volatile uint32 GTUC08;                                          //[0xF001C0BC] : GTU Configuration Register 8
    volatile uint32 GTUC09;                                          //[0xF001C0C0] : GTU Configuration Register 9
    volatile uint32 GTUC10;                                          //[0xF001C0C4] : GTU Configuration Register 10
    volatile uint32 GTUC11;                                          //[0xF001C0C8] : GTU Configuration Register 11
    volatile uint32 RESERVED3[13];                                   //[0xF001C0CC...0xF001C0FF] : reserved space
    volatile uint32 CCSV;                                            //[0xF001C100] : Communication Controller Status Vector
    volatile uint32 CCEV;                                            //[0xF001C104] : Communication Controller Error Vector
    volatile uint32 RESERVED4[2];                                    //[0xF001C108...0xF001C10F] : reserved space
    volatile uint32 SCV;                                             //[0xF001C110] : Slot Counter Value
    volatile uint32 MTCCV;                                           //[0xF001C114] : Macrotick and Cycle Counter Value
    volatile uint32 RCV;                                             //[0xF001C118] : Rate Correction Value
    volatile uint32 OCV;                                             //[0xF001C11C] : Offset Correction Value
    volatile uint32 SFS;                                             //[0xF001C120] : SYNC Frame Status
    volatile uint32 SWNIT;                                           //[0xF001C124] : Symbol Window and Network Idle Time Status
    volatile uint32 ACS;                                             //[0xF001C128] : Aggregated Channel Status
    volatile uint32 RESERVED5[1];                                    //[0xF001C12C...0xF001C12F] : reserved space
    volatile uint32 ESID01;                                          //[0xF001C130] : Even Sync ID Symbol Window 01
    volatile uint32 ESID02;                                          //[0xF001C134] : Even Sync ID Symbol Window 02
    volatile uint32 ESID03;                                          //[0xF001C138] : Even Sync ID Symbol Window 03
    volatile uint32 ESID04;                                          //[0xF001C13C] : Even Sync ID Symbol Window 04
    volatile uint32 ESID05;                                          //[0xF001C140] : Even Sync ID Symbol Window 05
    volatile uint32 ESID06;                                          //[0xF001C144] : Even Sync ID Symbol Window 06
    volatile uint32 ESID07;                                          //[0xF001C148] : Even Sync ID Symbol Window 07
    volatile uint32 ESID08;                                          //[0xF001C14C] : Even Sync ID Symbol Window 08
    volatile uint32 ESID09;                                          //[0xF001C150] : Even Sync ID Symbol Window 09
    volatile uint32 ESID10;                                          //[0xF001C154] : Even Sync ID Symbol Window 10
    volatile uint32 ESID11;                                          //[0xF001C158] : Even Sync ID Symbol Window 11
    volatile uint32 ESID12;                                          //[0xF001C15C] : Even Sync ID Symbol Window 12
    volatile uint32 ESID13;                                          //[0xF001C160] : Even Sync ID Symbol Window 13
    volatile uint32 ESID14;                                          //[0xF001C164] : Even Sync ID Symbol Window 14
    volatile uint32 ESID15;                                          //[0xF001C168] : Even Sync ID Symbol Window 15
    volatile uint32 RESERVED6[1];                                    //[0xF001C16C...0xF001C16F] : reserved space
    volatile uint32 OSID01;                                          //[0xF001C170] : Odd Sync ID Symbol Window 01
    volatile uint32 OSID02;                                          //[0xF001C174] : Odd Sync ID Symbol Window 02
    volatile uint32 OSID03;                                          //[0xF001C178] : Odd Sync ID Symbol Window 03
    volatile uint32 OSID04;                                          //[0xF001C17C] : Odd Sync ID Symbol Window 04
    volatile uint32 OSID05;                                          //[0xF001C180] : Odd Sync ID Symbol Window 05
    volatile uint32 OSID06;                                          //[0xF001C184] : Odd Sync ID Symbol Window 06
    volatile uint32 OSID07;                                          //[0xF001C188] : Odd Sync ID Symbol Window 07
    volatile uint32 OSID08;                                          //[0xF001C18C] : Odd Sync ID Symbol Window 08
    volatile uint32 OSID09;                                          //[0xF001C190] : Odd Sync ID Symbol Window 09
    volatile uint32 OSID10;                                          //[0xF001C194] : Odd Sync ID Symbol Window 10
    volatile uint32 OSID11;                                          //[0xF001C198] : Odd Sync ID Symbol Window 11
    volatile uint32 OSID12;                                          //[0xF001C19C] : Odd Sync ID Symbol Window 12
    volatile uint32 OSID13;                                          //[0xF001C1A0] : Odd Sync ID Symbol Window 13
    volatile uint32 OSID14;                                          //[0xF001C1A4] : Odd Sync ID Symbol Window 14
    volatile uint32 OSID15;                                          //[0xF001C1A8] : Odd Sync ID Symbol Window 15
    volatile uint32 RESERVED7[1];                                    //[0xF001C1AC...0xF001C1AF] : reserved space
    volatile uint32 NMV1;                                            //[0xF001C1B0] : Network Management Vector 1
    volatile uint32 NMV2;                                            //[0xF001C1B4] : Network Management Vector 2
    volatile uint32 NMV3;                                            //[0xF001C1B8] : Network Management Vector 3
    volatile uint32 RESERVED8[81];                                   //[0xF001C1BC...0xF001C2FF] : reserved space
    volatile uint32 MRC;                                             //[0xF001C300] : Message RAM Configuration
    volatile uint32 FRF;                                             //[0xF001C304] : FIFO Rejection Filter
    volatile uint32 FRFM;                                            //[0xF001C308] : FIFO Rejection Filter Mask
    volatile uint32 FCL;                                             //[0xF001C30C] : FIFO Critical Level
    volatile uint32 MHDS;                                            //[0xF001C310] : Message Handler Status
    volatile uint32 LDTS;                                            //[0xF001C314] : Last Dynamic Transmit Slot
    volatile uint32 FSR;                                             //[0xF001C318] : FIFO Status Register
    volatile uint32 MHDF;                                            //[0xF001C31C] : Message Handler Constraints Flags
    volatile uint32 TXRQ1;                                           //[0xF001C320] : Transmission Request Register 1
    volatile uint32 TXRQ2;                                           //[0xF001C324] : Transmission Request Register 2
    volatile uint32 TXRQ3;                                           //[0xF001C328] : Transmission Request Register 3
    volatile uint32 TXRQ4;                                           //[0xF001C32C] : Transmission Request Register 4
    volatile uint32 NDAT1;                                           //[0xF001C330] : New Data Register 1
    volatile uint32 NDAT2;                                           //[0xF001C334] : New Data Register 2
    volatile uint32 NDAT3;                                           //[0xF001C338] : New Data Register 3
    volatile uint32 NDAT4;                                           //[0xF001C33C] : New Data Register 4
    volatile uint32 MBSC1;                                           //[0xF001C340] : Message Buffer Status Changed 1
    volatile uint32 MBSC2;                                           //[0xF001C344] : Message Buffer Status Changed 2
    volatile uint32 MBSC3;                                           //[0xF001C348] : Message Buffer Status Changed 3
    volatile uint32 MBSC4;                                           //[0xF001C34C] : Message Buffer Status Changed 4
    volatile uint32 RESERVED9[22];                                   //[0xF001C350...0xF001C3A7] : reserved space
    volatile uint32 NDIC1;                                           //[0xF001C3A8] : New Data Interrupt Control 1
    volatile uint32 NDIC2;                                           //[0xF001C3AC] : New Data Interrupt Control 2
    volatile uint32 NDIC3;                                           //[0xF001C3B0] : New Data Interrupt Control 3
    volatile uint32 NDIC4;                                           //[0xF001C3B4] : New Data Interrupt Control 4
    volatile uint32 MSIC1;                                           //[0xF001C3B8] : Message Buffer Status Changed Interrupt Control 1
    volatile uint32 MSIC2;                                           //[0xF001C3BC] : Message Buffer Status Changed Interrupt Control 2
    volatile uint32 MSIC3;                                           //[0xF001C3C0] : Message Buffer Status Changed Interrupt Control 3
    volatile uint32 MSIC4;                                           //[0xF001C3C4] : Message Buffer Status Changed Interrupt Control 4
    volatile uint32 RESERVED10[10];                                  //[0xF001C3C8...0xF001C3EF] : reserved space
    volatile uint32 CREL;                                            //[0xF001C3F0] : Core Release Register
    volatile uint32 ENDN;                                            //[0xF001C3F4] : Endian Register
    volatile uint32 RESERVED11[2];                                   //[0xF001C3F8...0xF001C3FF] : reserved space
    volatile uint32 WRDS01;                                          //[0xF001C400] : Write Data Section 01
    volatile uint32 WRDS02;                                          //[0xF001C404] : Write Data Section 02
    volatile uint32 WRDS03;                                          //[0xF001C408] : Write Data Section 03
    volatile uint32 WRDS04;                                          //[0xF001C40C] : Write Data Section 04
    volatile uint32 WRDS05;                                          //[0xF001C410] : Write Data Section 05
    volatile uint32 WRDS06;                                          //[0xF001C414] : Write Data Section 06
    volatile uint32 WRDS07;                                          //[0xF001C418] : Write Data Section 07
    volatile uint32 WRDS08;                                          //[0xF001C41C] : Write Data Section 08
    volatile uint32 WRDS09;                                          //[0xF001C420] : Write Data Section 09
    volatile uint32 WRDS10;                                          //[0xF001C424] : Write Data Section 10
    volatile uint32 WRDS11;                                          //[0xF001C428] : Write Data Section 11
    volatile uint32 WRDS12;                                          //[0xF001C42C] : Write Data Section 12
    volatile uint32 WRDS13;                                          //[0xF001C430] : Write Data Section 13
    volatile uint32 WRDS14;                                          //[0xF001C434] : Write Data Section 14
    volatile uint32 WRDS15;                                          //[0xF001C438] : Write Data Section 15
    volatile uint32 WRDS16;                                          //[0xF001C43C] : Write Data Section 16
    volatile uint32 WRDS17;                                          //[0xF001C440] : Write Data Section 17
    volatile uint32 WRDS18;                                          //[0xF001C444] : Write Data Section 18
    volatile uint32 WRDS19;                                          //[0xF001C448] : Write Data Section 19
    volatile uint32 WRDS20;                                          //[0xF001C44C] : Write Data Section 20
    volatile uint32 WRDS21;                                          //[0xF001C450] : Write Data Section 21
    volatile uint32 WRDS22;                                          //[0xF001C454] : Write Data Section 22
    volatile uint32 WRDS23;                                          //[0xF001C458] : Write Data Section 23
    volatile uint32 WRDS24;                                          //[0xF001C45C] : Write Data Section 24
    volatile uint32 WRDS25;                                          //[0xF001C460] : Write Data Section 25
    volatile uint32 WRDS26;                                          //[0xF001C464] : Write Data Section 26
    volatile uint32 WRDS27;                                          //[0xF001C468] : Write Data Section 27
    volatile uint32 WRDS28;                                          //[0xF001C46C] : Write Data Section 28
    volatile uint32 WRDS29;                                          //[0xF001C470] : Write Data Section 29
    volatile uint32 WRDS30;                                          //[0xF001C474] : Write Data Section 30
    volatile uint32 WRDS31;                                          //[0xF001C478] : Write Data Section 31
    volatile uint32 WRDS32;                                          //[0xF001C47C] : Write Data Section 32
    volatile uint32 WRDS33;                                          //[0xF001C480] : Write Data Section 33
    volatile uint32 WRDS34;                                          //[0xF001C484] : Write Data Section 34
    volatile uint32 WRDS35;                                          //[0xF001C488] : Write Data Section 35
    volatile uint32 WRDS36;                                          //[0xF001C48C] : Write Data Section 36
    volatile uint32 WRDS37;                                          //[0xF001C490] : Write Data Section 37
    volatile uint32 WRDS38;                                          //[0xF001C494] : Write Data Section 38
    volatile uint32 WRDS39;                                          //[0xF001C498] : Write Data Section 39
    volatile uint32 WRDS40;                                          //[0xF001C49C] : Write Data Section 40
    volatile uint32 WRDS41;                                          //[0xF001C4A0] : Write Data Section 41
    volatile uint32 WRDS42;                                          //[0xF001C4A4] : Write Data Section 42
    volatile uint32 WRDS43;                                          //[0xF001C4A8] : Write Data Section 43
    volatile uint32 WRDS44;                                          //[0xF001C4AC] : Write Data Section 44
    volatile uint32 WRDS45;                                          //[0xF001C4B0] : Write Data Section 45
    volatile uint32 WRDS46;                                          //[0xF001C4B4] : Write Data Section 46
    volatile uint32 WRDS47;                                          //[0xF001C4B8] : Write Data Section 47
    volatile uint32 WRDS48;                                          //[0xF001C4BC] : Write Data Section 48
    volatile uint32 WRDS49;                                          //[0xF001C4C0] : Write Data Section 49
    volatile uint32 WRDS50;                                          //[0xF001C4C4] : Write Data Section 50
    volatile uint32 WRDS51;                                          //[0xF001C4C8] : Write Data Section 51
    volatile uint32 WRDS52;                                          //[0xF001C4CC] : Write Data Section 52
    volatile uint32 WRDS53;                                          //[0xF001C4D0] : Write Data Section 53
    volatile uint32 WRDS54;                                          //[0xF001C4D4] : Write Data Section 54
    volatile uint32 WRDS55;                                          //[0xF001C4D8] : Write Data Section 55
    volatile uint32 WRDS56;                                          //[0xF001C4DC] : Write Data Section 56
    volatile uint32 WRDS57;                                          //[0xF001C4E0] : Write Data Section 57
    volatile uint32 WRDS58;                                          //[0xF001C4E4] : Write Data Section 58
    volatile uint32 WRDS59;                                          //[0xF001C4E8] : Write Data Section 59
    volatile uint32 WRDS60;                                          //[0xF001C4EC] : Write Data Section 60
    volatile uint32 WRDS61;                                          //[0xF001C4F0] : Write Data Section 61
    volatile uint32 WRDS62;                                          //[0xF001C4F4] : Write Data Section 62
    volatile uint32 WRDS63;                                          //[0xF001C4F8] : Write Data Section 63
    volatile uint32 WRDS64;                                          //[0xF001C4FC] : Write Data Section 64
    volatile uint32 WRHS1;                                           //[0xF001C500] : Write Header Section 1
    volatile uint32 WRHS2;                                           //[0xF001C504] : Write Header Section 2
    volatile uint32 WRHS3;                                           //[0xF001C508] : Write Header Section 3
    volatile uint32 RESERVED12[1];                                   //[0xF001C50C...0xF001C50F] : reserved space
    volatile uint32 IBCM;                                            //[0xF001C510] : Input Buffer Command Mask
    volatile uint32 IBCR;                                            //[0xF001C514] : Input Buffer Command Request
    volatile uint32 RESERVED13[58];                                  //[0xF001C518...0xF001C5FF] : reserved space
    volatile uint32 RDDS01;                                          //[0xF001C600] : Read Data Section 01
    volatile uint32 RDDS02;                                          //[0xF001C604] : Read Data Section 02
    volatile uint32 RDDS03;                                          //[0xF001C608] : Read Data Section 03
    volatile uint32 RDDS04;                                          //[0xF001C60C] : Read Data Section 04
    volatile uint32 RDDS05;                                          //[0xF001C610] : Read Data Section 05
    volatile uint32 RDDS06;                                          //[0xF001C614] : Read Data Section 06
    volatile uint32 RDDS07;                                          //[0xF001C618] : Read Data Section 07
    volatile uint32 RDDS08;                                          //[0xF001C61C] : Read Data Section 08
    volatile uint32 RDDS09;                                          //[0xF001C620] : Read Data Section 09
    volatile uint32 RDDS10;                                          //[0xF001C624] : Read Data Section 10
    volatile uint32 RDDS11;                                          //[0xF001C628] : Read Data Section 11
    volatile uint32 RDDS12;                                          //[0xF001C62C] : Read Data Section 12
    volatile uint32 RDDS13;                                          //[0xF001C630] : Read Data Section 13
    volatile uint32 RDDS14;                                          //[0xF001C634] : Read Data Section 14
    volatile uint32 RDDS15;                                          //[0xF001C638] : Read Data Section 15
    volatile uint32 RDDS16;                                          //[0xF001C63C] : Read Data Section 16
    volatile uint32 RDDS17;                                          //[0xF001C640] : Read Data Section 17
    volatile uint32 RDDS18;                                          //[0xF001C644] : Read Data Section 18
    volatile uint32 RDDS19;                                          //[0xF001C648] : Read Data Section 19
    volatile uint32 RDDS20;                                          //[0xF001C64C] : Read Data Section 20
    volatile uint32 RDDS21;                                          //[0xF001C650] : Read Data Section 21
    volatile uint32 RDDS22;                                          //[0xF001C654] : Read Data Section 22
    volatile uint32 RDDS23;                                          //[0xF001C658] : Read Data Section 23
    volatile uint32 RDDS24;                                          //[0xF001C65C] : Read Data Section 24
    volatile uint32 RDDS25;                                          //[0xF001C660] : Read Data Section 25
    volatile uint32 RDDS26;                                          //[0xF001C664] : Read Data Section 26
    volatile uint32 RDDS27;                                          //[0xF001C668] : Read Data Section 27
    volatile uint32 RDDS28;                                          //[0xF001C66C] : Read Data Section 28
    volatile uint32 RDDS29;                                          //[0xF001C670] : Read Data Section 29
    volatile uint32 RDDS30;                                          //[0xF001C674] : Read Data Section 30
    volatile uint32 RDDS31;                                          //[0xF001C678] : Read Data Section 31
    volatile uint32 RDDS32;                                          //[0xF001C67C] : Read Data Section 32
    volatile uint32 RDDS33;                                          //[0xF001C680] : Read Data Section 33
    volatile uint32 RDDS34;                                          //[0xF001C684] : Read Data Section 34
    volatile uint32 RDDS35;                                          //[0xF001C688] : Read Data Section 35
    volatile uint32 RDDS36;                                          //[0xF001C68C] : Read Data Section 36
    volatile uint32 RDDS37;                                          //[0xF001C690] : Read Data Section 37
    volatile uint32 RDDS38;                                          //[0xF001C694] : Read Data Section 38
    volatile uint32 RDDS39;                                          //[0xF001C698] : Read Data Section 39
    volatile uint32 RDDS40;                                          //[0xF001C69C] : Read Data Section 40
    volatile uint32 RDDS41;                                          //[0xF001C6A0] : Read Data Section 41
    volatile uint32 RDDS42;                                          //[0xF001C6A4] : Read Data Section 42
    volatile uint32 RDDS43;                                          //[0xF001C6A8] : Read Data Section 43
    volatile uint32 RDDS44;                                          //[0xF001C6AC] : Read Data Section 44
    volatile uint32 RDDS45;                                          //[0xF001C6B0] : Read Data Section 45
    volatile uint32 RDDS46;                                          //[0xF001C6B4] : Read Data Section 46
    volatile uint32 RDDS47;                                          //[0xF001C6B8] : Read Data Section 47
    volatile uint32 RDDS48;                                          //[0xF001C6BC] : Read Data Section 48
    volatile uint32 RDDS49;                                          //[0xF001C6C0] : Read Data Section 49
    volatile uint32 RDDS50;                                          //[0xF001C6C4] : Read Data Section 50
    volatile uint32 RDDS51;                                          //[0xF001C6C8] : Read Data Section 51
    volatile uint32 RDDS52;                                          //[0xF001C6CC] : Read Data Section 52
    volatile uint32 RDDS53;                                          //[0xF001C6D0] : Read Data Section 53
    volatile uint32 RDDS54;                                          //[0xF001C6D4] : Read Data Section 54
    volatile uint32 RDDS55;                                          //[0xF001C6D8] : Read Data Section 55
    volatile uint32 RDDS56;                                          //[0xF001C6DC] : Read Data Section 56
    volatile uint32 RDDS57;                                          //[0xF001C6E0] : Read Data Section 57
    volatile uint32 RDDS58;                                          //[0xF001C6E4] : Read Data Section 58
    volatile uint32 RDDS59;                                          //[0xF001C6E8] : Read Data Section 59
    volatile uint32 RDDS60;                                          //[0xF001C6EC] : Read Data Section 60
    volatile uint32 RDDS61;                                          //[0xF001C6F0] : Read Data Section 61
    volatile uint32 RDDS62;                                          //[0xF001C6F4] : Read Data Section 62
    volatile uint32 RDDS63;                                          //[0xF001C6F8] : Read Data Section 63
    volatile uint32 RDDS64;                                          //[0xF001C6FC] : Read Data Section 64
    volatile uint32 RDHS1;                                           //[0xF001C700] : Read Header Section 1
    volatile uint32 RDHS2;                                           //[0xF001C704] : Read Header Section 2
    volatile uint32 RDHS3;                                           //[0xF001C708] : Read Header Section 3
    volatile uint32 MBS;                                             //[0xF001C70C] : Message Buffer Status
    volatile uint32 OBCM;                                            //[0xF001C710] : Output Buffer Command Mask
    volatile uint32 OBCR;                                            //[0xF001C714] : Output Buffer Command Request
    volatile uint32 RESERVED14[86];                                  //[0xF001C718...0xF001C86F] : reserved space
    volatile uint32 OTSS;                                            //[0xF001C870] : OCDS Trigger Set Select
    volatile uint32 RESERVED15[29];                                  //[0xF001C874...0xF001C8E7] : reserved space
    volatile uint32 OCS;                                             //[0xF001C8E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF001C8EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF001C8F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF001C8F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF001C8F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF001C8FC] : Access Enable Register 0
} rba_Reg_ERAY_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_ERAY_tst ERAY            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_ERAY_CLC_DISR (RW) */
#define RBA_REG_ERAY_CLC_DISR_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CLC_DISR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CLC_DISS (RH) */
#define RBA_REG_ERAY_CLC_DISS_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_CLC_DISS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CLC_EDIS (RW) */
#define RBA_REG_ERAY_CLC_EDIS_POS                                          RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_CLC_EDIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CLC_RMC (RW) */
#define RBA_REG_ERAY_CLC_RMC_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_CLC_RMC_LEN                                           RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_CUST1_INT0 (RWH) */
#define RBA_REG_ERAY_CUST1_INT0_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CUST1_INT0_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_OEN (RW) */
#define RBA_REG_ERAY_CUST1_OEN_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_CUST1_OEN_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_IEN (RW) */
#define RBA_REG_ERAY_CUST1_IEN_POS                                         RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_CUST1_IEN_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_IBFS (RH) */
#define RBA_REG_ERAY_CUST1_IBFS_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_CUST1_IBFS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_IBF1PAG (RW) */
#define RBA_REG_ERAY_CUST1_IBF1PAG_POS                                     RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_CUST1_IBF1PAG_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_IBF2PAG (RW) */
#define RBA_REG_ERAY_CUST1_IBF2PAG_POS                                     RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_CUST1_IBF2PAG_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_RISA (RW) */
#define RBA_REG_ERAY_CUST1_RISA_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_CUST1_RISA_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_CUST1_RISB (RW) */
#define RBA_REG_ERAY_CUST1_RISB_POS                                        RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_CUST1_RISB_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_CUST1_STPWTS (RW) */
#define RBA_REG_ERAY_CUST1_STPWTS_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_CUST1_STPWTS_LEN                                      RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_ID_MOD_REV (R) */
#define RBA_REG_ERAY_ID_MOD_REV_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ID_MOD_REV_LEN                                        RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_ID_MOD_TYPE (R) */
#define RBA_REG_ERAY_ID_MOD_TYPE_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_ID_MOD_TYPE_LEN                                       RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_ID_MOD_NUMBER (R) */
#define RBA_REG_ERAY_ID_MOD_NUMBER_POS                                     RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_ID_MOD_NUMBER_LEN                                     RBA_REG_ERAY_UL(16)

/* RBA_REG_ERAY_CUST3_TO (RW) */
#define RBA_REG_ERAY_CUST3_TO_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CUST3_TO_LEN                                          RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_TEST1_WRTEN (RW) */
#define RBA_REG_ERAY_TEST1_WRTEN_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_TEST1_WRTEN_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_ELBE (RW) */
#define RBA_REG_ERAY_TEST1_ELBE_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_TEST1_ELBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TMC (RW) */
#define RBA_REG_ERAY_TEST1_TMC_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_TEST1_TMC_LEN                                         RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_TEST1_AOA (RH) */
#define RBA_REG_ERAY_TEST1_AOA_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_TEST1_AOA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_AOB (RH) */
#define RBA_REG_ERAY_TEST1_AOB_POS                                         RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_TEST1_AOB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_RXA (RH) */
#define RBA_REG_ERAY_TEST1_RXA_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_TEST1_RXA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_RXB (RH) */
#define RBA_REG_ERAY_TEST1_RXB_POS                                         RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_TEST1_RXB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TXA (RWH) */
#define RBA_REG_ERAY_TEST1_TXA_POS                                         RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_TEST1_TXA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TXB (RWH) */
#define RBA_REG_ERAY_TEST1_TXB_POS                                         RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_TEST1_TXB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TXENA (RWH) */
#define RBA_REG_ERAY_TEST1_TXENA_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_TEST1_TXENA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TXENB (RWH) */
#define RBA_REG_ERAY_TEST1_TXENB_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_TEST1_TXENB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_CERA (RH) */
#define RBA_REG_ERAY_TEST1_CERA_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_TEST1_CERA_LEN                                        RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_TEST1_CERB (RH) */
#define RBA_REG_ERAY_TEST1_CERB_POS                                        RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_TEST1_CERB_LEN                                        RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_TEST2_RS (RW) */
#define RBA_REG_ERAY_TEST2_RS_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_TEST2_RS_LEN                                          RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_TEST2_SSEL (RW) */
#define RBA_REG_ERAY_TEST2_SSEL_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_TEST2_SSEL_LEN                                        RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_TEST2_WRECC (RW) */
#define RBA_REG_ERAY_TEST2_WRECC_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_TEST2_WRECC_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_LCK_CLK (W) */
#define RBA_REG_ERAY_LCK_CLK_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_LCK_CLK_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_LCK_TMK (W) */
#define RBA_REG_ERAY_LCK_TMK_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_LCK_TMK_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_EIR_PEMC (RWH) */
#define RBA_REG_ERAY_EIR_PEMC_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_EIR_PEMC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_CNA (RWH) */
#define RBA_REG_ERAY_EIR_CNA_POS                                           RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_EIR_CNA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_SFBM (RWH) */
#define RBA_REG_ERAY_EIR_SFBM_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_EIR_SFBM_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_SFO (RWH) */
#define RBA_REG_ERAY_EIR_SFO_POS                                           RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_EIR_SFO_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_CCF (RWH) */
#define RBA_REG_ERAY_EIR_CCF_POS                                           RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_EIR_CCF_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_CCL (RWH) */
#define RBA_REG_ERAY_EIR_CCL_POS                                           RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_EIR_CCL_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_EERR (RH) */
#define RBA_REG_ERAY_EIR_EERR_POS                                          RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_EIR_EERR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_RFO (RH) */
#define RBA_REG_ERAY_EIR_RFO_POS                                           RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_EIR_RFO_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_EFA (RWH) */
#define RBA_REG_ERAY_EIR_EFA_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_EIR_EFA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_IIBA (RWH) */
#define RBA_REG_ERAY_EIR_IIBA_POS                                          RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_EIR_IIBA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_IOBA (RWH) */
#define RBA_REG_ERAY_EIR_IOBA_POS                                          RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_EIR_IOBA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_MHF (RWH) */
#define RBA_REG_ERAY_EIR_MHF_POS                                           RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_EIR_MHF_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_EDA (RWH) */
#define RBA_REG_ERAY_EIR_EDA_POS                                           RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_EIR_EDA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_LTVA (RWH) */
#define RBA_REG_ERAY_EIR_LTVA_POS                                          RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_EIR_LTVA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_TABA (RWH) */
#define RBA_REG_ERAY_EIR_TABA_POS                                          RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_EIR_TABA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_EDB (RWH) */
#define RBA_REG_ERAY_EIR_EDB_POS                                           RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_EIR_EDB_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_LTVB (RWH) */
#define RBA_REG_ERAY_EIR_LTVB_POS                                          RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_EIR_LTVB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_TABB (RWH) */
#define RBA_REG_ERAY_EIR_TABB_POS                                          RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_EIR_TABB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_WST (RWH) */
#define RBA_REG_ERAY_SIR_WST_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SIR_WST_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_CAS (RWH) */
#define RBA_REG_ERAY_SIR_CAS_POS                                           RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SIR_CAS_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_CYCS (RWH) */
#define RBA_REG_ERAY_SIR_CYCS_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SIR_CYCS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TXI (RWH) */
#define RBA_REG_ERAY_SIR_TXI_POS                                           RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SIR_TXI_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_RXI (RWH) */
#define RBA_REG_ERAY_SIR_RXI_POS                                           RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SIR_RXI_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_RFNE (RH) */
#define RBA_REG_ERAY_SIR_RFNE_POS                                          RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SIR_RFNE_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_RFCL (RH) */
#define RBA_REG_ERAY_SIR_RFCL_POS                                          RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SIR_RFCL_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_NMVC (RWH) */
#define RBA_REG_ERAY_SIR_NMVC_POS                                          RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SIR_NMVC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TI0 (RWH) */
#define RBA_REG_ERAY_SIR_TI0_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SIR_TI0_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TI1 (RWH) */
#define RBA_REG_ERAY_SIR_TI1_POS                                           RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SIR_TI1_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TIBC (RWH) */
#define RBA_REG_ERAY_SIR_TIBC_POS                                          RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SIR_TIBC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TOBC (RWH) */
#define RBA_REG_ERAY_SIR_TOBC_POS                                          RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SIR_TOBC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_SWE (RWH) */
#define RBA_REG_ERAY_SIR_SWE_POS                                           RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SIR_SWE_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_SUCS (RWH) */
#define RBA_REG_ERAY_SIR_SUCS_POS                                          RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_SIR_SUCS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_MBSI (RWH) */
#define RBA_REG_ERAY_SIR_MBSI_POS                                          RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_SIR_MBSI_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_SDS (RWH) */
#define RBA_REG_ERAY_SIR_SDS_POS                                           RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_SIR_SDS_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_WUPA (RWH) */
#define RBA_REG_ERAY_SIR_WUPA_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SIR_WUPA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_MTSA (RWH) */
#define RBA_REG_ERAY_SIR_MTSA_POS                                          RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SIR_MTSA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_WUPB (RWH) */
#define RBA_REG_ERAY_SIR_WUPB_POS                                          RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SIR_WUPB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_MTSB (RWH) */
#define RBA_REG_ERAY_SIR_MTSB_POS                                          RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SIR_MTSB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_PEMCL (RW) */
#define RBA_REG_ERAY_EILS_PEMCL_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_EILS_PEMCL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_CNAL (RW) */
#define RBA_REG_ERAY_EILS_CNAL_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_EILS_CNAL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_SFBML (RW) */
#define RBA_REG_ERAY_EILS_SFBML_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_EILS_SFBML_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_SFOL (RW) */
#define RBA_REG_ERAY_EILS_SFOL_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_EILS_SFOL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_CCFL (RW) */
#define RBA_REG_ERAY_EILS_CCFL_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_EILS_CCFL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_CCLL (RW) */
#define RBA_REG_ERAY_EILS_CCLL_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_EILS_CCLL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_EERRL (RW) */
#define RBA_REG_ERAY_EILS_EERRL_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_EILS_EERRL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_RFOL (RW) */
#define RBA_REG_ERAY_EILS_RFOL_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_EILS_RFOL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_EFAL (RW) */
#define RBA_REG_ERAY_EILS_EFAL_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_EILS_EFAL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_IIBAL (RW) */
#define RBA_REG_ERAY_EILS_IIBAL_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_EILS_IIBAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_IOBAL (RW) */
#define RBA_REG_ERAY_EILS_IOBAL_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_EILS_IOBAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_MHFL (RW) */
#define RBA_REG_ERAY_EILS_MHFL_POS                                         RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_EILS_MHFL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_EDAL (RW) */
#define RBA_REG_ERAY_EILS_EDAL_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_EILS_EDAL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_LTVAL (RW) */
#define RBA_REG_ERAY_EILS_LTVAL_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_EILS_LTVAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_TABAL (RW) */
#define RBA_REG_ERAY_EILS_TABAL_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_EILS_TABAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_EDBL (RW) */
#define RBA_REG_ERAY_EILS_EDBL_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_EILS_EDBL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_LTVBL (RW) */
#define RBA_REG_ERAY_EILS_LTVBL_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_EILS_LTVBL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_TABBL (RW) */
#define RBA_REG_ERAY_EILS_TABBL_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_EILS_TABBL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_WSTL (RW) */
#define RBA_REG_ERAY_SILS_WSTL_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SILS_WSTL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_CASL (RW) */
#define RBA_REG_ERAY_SILS_CASL_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SILS_CASL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_CYCSL (RW) */
#define RBA_REG_ERAY_SILS_CYCSL_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SILS_CYCSL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TXIL (RW) */
#define RBA_REG_ERAY_SILS_TXIL_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SILS_TXIL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_RXIL (RW) */
#define RBA_REG_ERAY_SILS_RXIL_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SILS_RXIL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_RFNEL (RW) */
#define RBA_REG_ERAY_SILS_RFNEL_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SILS_RFNEL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_RFCLL (RW) */
#define RBA_REG_ERAY_SILS_RFCLL_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SILS_RFCLL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_NMVCL (RW) */
#define RBA_REG_ERAY_SILS_NMVCL_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SILS_NMVCL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TI0L (RW) */
#define RBA_REG_ERAY_SILS_TI0L_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SILS_TI0L_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TI1L (RW) */
#define RBA_REG_ERAY_SILS_TI1L_POS                                         RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SILS_TI1L_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TIBCL (RW) */
#define RBA_REG_ERAY_SILS_TIBCL_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SILS_TIBCL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TOBCL (RW) */
#define RBA_REG_ERAY_SILS_TOBCL_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SILS_TOBCL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_SWEL (RW) */
#define RBA_REG_ERAY_SILS_SWEL_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SILS_SWEL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_SUCSL (RW) */
#define RBA_REG_ERAY_SILS_SUCSL_POS                                        RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_SILS_SUCSL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_MBSIL (RW) */
#define RBA_REG_ERAY_SILS_MBSIL_POS                                        RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_SILS_MBSIL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_SDSL (RW) */
#define RBA_REG_ERAY_SILS_SDSL_POS                                         RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_SILS_SDSL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_WUPAL (RW) */
#define RBA_REG_ERAY_SILS_WUPAL_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SILS_WUPAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_MTSAL (RW) */
#define RBA_REG_ERAY_SILS_MTSAL_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SILS_MTSAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_WUPBL (RW) */
#define RBA_REG_ERAY_SILS_WUPBL_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SILS_WUPBL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_MTSBL (RW) */
#define RBA_REG_ERAY_SILS_MTSBL_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SILS_MTSBL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_PEMCE (RWH) */
#define RBA_REG_ERAY_EIES_PEMCE_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_EIES_PEMCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_CNAE (RWH) */
#define RBA_REG_ERAY_EIES_CNAE_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_EIES_CNAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_SFBME (RWH) */
#define RBA_REG_ERAY_EIES_SFBME_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_EIES_SFBME_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_SFOE (RWH) */
#define RBA_REG_ERAY_EIES_SFOE_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_EIES_SFOE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_CCFE (RWH) */
#define RBA_REG_ERAY_EIES_CCFE_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_EIES_CCFE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_CCLE (RWH) */
#define RBA_REG_ERAY_EIES_CCLE_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_EIES_CCLE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_EERRE (RWH) */
#define RBA_REG_ERAY_EIES_EERRE_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_EIES_EERRE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_RFOE (RWH) */
#define RBA_REG_ERAY_EIES_RFOE_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_EIES_RFOE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_EFAE (RWH) */
#define RBA_REG_ERAY_EIES_EFAE_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_EIES_EFAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_IIBAE (RWH) */
#define RBA_REG_ERAY_EIES_IIBAE_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_EIES_IIBAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_IOBAE (RWH) */
#define RBA_REG_ERAY_EIES_IOBAE_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_EIES_IOBAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_MHFE (RWH) */
#define RBA_REG_ERAY_EIES_MHFE_POS                                         RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_EIES_MHFE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_EDAE (RWH) */
#define RBA_REG_ERAY_EIES_EDAE_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_EIES_EDAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_LTVAE (RWH) */
#define RBA_REG_ERAY_EIES_LTVAE_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_EIES_LTVAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_TABAE (RWH) */
#define RBA_REG_ERAY_EIES_TABAE_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_EIES_TABAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_EDBE (RWH) */
#define RBA_REG_ERAY_EIES_EDBE_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_EIES_EDBE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_LTVBE (RWH) */
#define RBA_REG_ERAY_EIES_LTVBE_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_EIES_LTVBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_TABBE (RWH) */
#define RBA_REG_ERAY_EIES_TABBE_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_EIES_TABBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_PEMCE (RWH) */
#define RBA_REG_ERAY_EIER_PEMCE_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_EIER_PEMCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_CNAE (RWH) */
#define RBA_REG_ERAY_EIER_CNAE_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_EIER_CNAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_SFBME (RWH) */
#define RBA_REG_ERAY_EIER_SFBME_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_EIER_SFBME_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_SFOE (RWH) */
#define RBA_REG_ERAY_EIER_SFOE_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_EIER_SFOE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_CCFE (RWH) */
#define RBA_REG_ERAY_EIER_CCFE_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_EIER_CCFE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_CCLE (RWH) */
#define RBA_REG_ERAY_EIER_CCLE_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_EIER_CCLE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_EERRE (RWH) */
#define RBA_REG_ERAY_EIER_EERRE_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_EIER_EERRE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_RFOE (RWH) */
#define RBA_REG_ERAY_EIER_RFOE_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_EIER_RFOE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_EFAE (RWH) */
#define RBA_REG_ERAY_EIER_EFAE_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_EIER_EFAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_IIBAE (RWH) */
#define RBA_REG_ERAY_EIER_IIBAE_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_EIER_IIBAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_IOBAE (RWH) */
#define RBA_REG_ERAY_EIER_IOBAE_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_EIER_IOBAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_MHFE (RWH) */
#define RBA_REG_ERAY_EIER_MHFE_POS                                         RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_EIER_MHFE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_EDAE (RWH) */
#define RBA_REG_ERAY_EIER_EDAE_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_EIER_EDAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_LTVAE (RWH) */
#define RBA_REG_ERAY_EIER_LTVAE_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_EIER_LTVAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_TABAE (RWH) */
#define RBA_REG_ERAY_EIER_TABAE_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_EIER_TABAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_EDBE (RWH) */
#define RBA_REG_ERAY_EIER_EDBE_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_EIER_EDBE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_LTVBE (RWH) */
#define RBA_REG_ERAY_EIER_LTVBE_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_EIER_LTVBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_TABBE (RWH) */
#define RBA_REG_ERAY_EIER_TABBE_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_EIER_TABBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_WSTE (RWH) */
#define RBA_REG_ERAY_SIES_WSTE_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SIES_WSTE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_CASE (RWH) */
#define RBA_REG_ERAY_SIES_CASE_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SIES_CASE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_CYCSE (RWH) */
#define RBA_REG_ERAY_SIES_CYCSE_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SIES_CYCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TXIE (RWH) */
#define RBA_REG_ERAY_SIES_TXIE_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SIES_TXIE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_RXIE (RWH) */
#define RBA_REG_ERAY_SIES_RXIE_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SIES_RXIE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_RFNEE (RWH) */
#define RBA_REG_ERAY_SIES_RFNEE_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SIES_RFNEE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_RFCLE (RWH) */
#define RBA_REG_ERAY_SIES_RFCLE_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SIES_RFCLE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_NMVCE (RWH) */
#define RBA_REG_ERAY_SIES_NMVCE_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SIES_NMVCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TI0E (RWH) */
#define RBA_REG_ERAY_SIES_TI0E_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SIES_TI0E_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TI1E (RWH) */
#define RBA_REG_ERAY_SIES_TI1E_POS                                         RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SIES_TI1E_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TIBCE (RWH) */
#define RBA_REG_ERAY_SIES_TIBCE_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SIES_TIBCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TOBCE (RWH) */
#define RBA_REG_ERAY_SIES_TOBCE_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SIES_TOBCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_SWEE (RWH) */
#define RBA_REG_ERAY_SIES_SWEE_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SIES_SWEE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_SUCSE (RWH) */
#define RBA_REG_ERAY_SIES_SUCSE_POS                                        RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_SIES_SUCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_MBSIE (RWH) */
#define RBA_REG_ERAY_SIES_MBSIE_POS                                        RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_SIES_MBSIE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_SDSE (RWH) */
#define RBA_REG_ERAY_SIES_SDSE_POS                                         RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_SIES_SDSE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_WUPAE (RWH) */
#define RBA_REG_ERAY_SIES_WUPAE_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SIES_WUPAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_MTSAE (RWH) */
#define RBA_REG_ERAY_SIES_MTSAE_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SIES_MTSAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_WUPBE (RWH) */
#define RBA_REG_ERAY_SIES_WUPBE_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SIES_WUPBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_MTSBE (RWH) */
#define RBA_REG_ERAY_SIES_MTSBE_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SIES_MTSBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_WSTE (RWH) */
#define RBA_REG_ERAY_SIER_WSTE_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SIER_WSTE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_CASE (RWH) */
#define RBA_REG_ERAY_SIER_CASE_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SIER_CASE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_CYCSE (RWH) */
#define RBA_REG_ERAY_SIER_CYCSE_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SIER_CYCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TXIE (RWH) */
#define RBA_REG_ERAY_SIER_TXIE_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SIER_TXIE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_RXIE (RWH) */
#define RBA_REG_ERAY_SIER_RXIE_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SIER_RXIE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_RFNEE (RWH) */
#define RBA_REG_ERAY_SIER_RFNEE_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SIER_RFNEE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_RFCLE (RWH) */
#define RBA_REG_ERAY_SIER_RFCLE_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SIER_RFCLE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_NMVCE (RWH) */
#define RBA_REG_ERAY_SIER_NMVCE_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SIER_NMVCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TI0E (RWH) */
#define RBA_REG_ERAY_SIER_TI0E_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SIER_TI0E_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TI1E (RWH) */
#define RBA_REG_ERAY_SIER_TI1E_POS                                         RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SIER_TI1E_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TIBCE (RWH) */
#define RBA_REG_ERAY_SIER_TIBCE_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SIER_TIBCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TOBCE (RWH) */
#define RBA_REG_ERAY_SIER_TOBCE_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SIER_TOBCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_SWEE (RWH) */
#define RBA_REG_ERAY_SIER_SWEE_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SIER_SWEE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_SUCSE (RWH) */
#define RBA_REG_ERAY_SIER_SUCSE_POS                                        RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_SIER_SUCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_MBSIE (RWH) */
#define RBA_REG_ERAY_SIER_MBSIE_POS                                        RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_SIER_MBSIE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_SDSE (RWH) */
#define RBA_REG_ERAY_SIER_SDSE_POS                                         RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_SIER_SDSE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_WUPAE (RWH) */
#define RBA_REG_ERAY_SIER_WUPAE_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SIER_WUPAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_MTSAE (RWH) */
#define RBA_REG_ERAY_SIER_MTSAE_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SIER_MTSAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_WUPBE (RWH) */
#define RBA_REG_ERAY_SIER_WUPBE_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SIER_WUPBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_MTSBE (RWH) */
#define RBA_REG_ERAY_SIER_MTSBE_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SIER_MTSBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ILE_EINT0 (RW) */
#define RBA_REG_ERAY_ILE_EINT0_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ILE_EINT0_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ILE_EINT1 (RW) */
#define RBA_REG_ERAY_ILE_EINT1_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_ILE_EINT1_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T0C_T0RC (RWH) */
#define RBA_REG_ERAY_T0C_T0RC_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_T0C_T0RC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T0C_T0MS (RW) */
#define RBA_REG_ERAY_T0C_T0MS_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_T0C_T0MS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T0C_T0CC (RW) */
#define RBA_REG_ERAY_T0C_T0CC_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_T0C_T0CC_LEN                                          RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_T0C_T0MO (RW) */
#define RBA_REG_ERAY_T0C_T0MO_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_T0C_T0MO_LEN                                          RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_T1C_T1RC (RWH) */
#define RBA_REG_ERAY_T1C_T1RC_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_T1C_T1RC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T1C_T1MS (RW) */
#define RBA_REG_ERAY_T1C_T1MS_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_T1C_T1MS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T1C_T1MC (RW) */
#define RBA_REG_ERAY_T1C_T1MC_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_T1C_T1MC_LEN                                          RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_STPW1_ESWT (RWH) */
#define RBA_REG_ERAY_STPW1_ESWT_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_STPW1_ESWT_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_SWMS (RW) */
#define RBA_REG_ERAY_STPW1_SWMS_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_STPW1_SWMS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_EDGE (RW) */
#define RBA_REG_ERAY_STPW1_EDGE_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_STPW1_EDGE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_SSWT (RWH) */
#define RBA_REG_ERAY_STPW1_SSWT_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_STPW1_SSWT_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_EETP (RW) */
#define RBA_REG_ERAY_STPW1_EETP_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_STPW1_EETP_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_EINT0 (RW) */
#define RBA_REG_ERAY_STPW1_EINT0_POS                                       RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_STPW1_EINT0_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_EINT1 (RW) */
#define RBA_REG_ERAY_STPW1_EINT1_POS                                       RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_STPW1_EINT1_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_SCCV (RH) */
#define RBA_REG_ERAY_STPW1_SCCV_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_STPW1_SCCV_LEN                                        RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_STPW1_SMTV (RH) */
#define RBA_REG_ERAY_STPW1_SMTV_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_STPW1_SMTV_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_STPW2_SSCVA (RH) */
#define RBA_REG_ERAY_STPW2_SSCVA_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_STPW2_SSCVA_LEN                                       RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_STPW2_SSCVB (RH) */
#define RBA_REG_ERAY_STPW2_SSCVB_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_STPW2_SSCVB_LEN                                       RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_SUCC1_CMD (RWH) */
#define RBA_REG_ERAY_SUCC1_CMD_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SUCC1_CMD_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SUCC1_PBSY (RH) */
#define RBA_REG_ERAY_SUCC1_PBSY_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SUCC1_PBSY_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_TXST (RW) */
#define RBA_REG_ERAY_SUCC1_TXST_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SUCC1_TXST_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_TXSY (RW) */
#define RBA_REG_ERAY_SUCC1_TXSY_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SUCC1_TXSY_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_CSA (RW) */
#define RBA_REG_ERAY_SUCC1_CSA_POS                                         RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SUCC1_CSA_LEN                                         RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_SUCC1_PTA (RW) */
#define RBA_REG_ERAY_SUCC1_PTA_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SUCC1_PTA_LEN                                         RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_SUCC1_WUCS (RW) */
#define RBA_REG_ERAY_SUCC1_WUCS_POS                                        RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_SUCC1_WUCS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_TSM (RW) */
#define RBA_REG_ERAY_SUCC1_TSM_POS                                         RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_SUCC1_TSM_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_HCSE (RW) */
#define RBA_REG_ERAY_SUCC1_HCSE_POS                                        RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_SUCC1_HCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_MTSA (RW) */
#define RBA_REG_ERAY_SUCC1_MTSA_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SUCC1_MTSA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_MTSB (RW) */
#define RBA_REG_ERAY_SUCC1_MTSB_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SUCC1_MTSB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_CCHA (RW) */
#define RBA_REG_ERAY_SUCC1_CCHA_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_SUCC1_CCHA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_CCHB (RW) */
#define RBA_REG_ERAY_SUCC1_CCHB_POS                                        RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_SUCC1_CCHB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC2_LT (RW) */
#define RBA_REG_ERAY_SUCC2_LT_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SUCC2_LT_LEN                                          RBA_REG_ERAY_UL(21)

/* RBA_REG_ERAY_SUCC2_LTN (RW) */
#define RBA_REG_ERAY_SUCC2_LTN_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SUCC2_LTN_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SUCC3_WCP (RW) */
#define RBA_REG_ERAY_SUCC3_WCP_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SUCC3_WCP_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SUCC3_WCF (RW) */
#define RBA_REG_ERAY_SUCC3_WCF_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SUCC3_WCF_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_NEMC_NML (RW) */
#define RBA_REG_ERAY_NEMC_NML_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NEMC_NML_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_PRTC1_TSST (RW) */
#define RBA_REG_ERAY_PRTC1_TSST_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_PRTC1_TSST_LEN                                        RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_PRTC1_CASM (RW) */
#define RBA_REG_ERAY_PRTC1_CASM_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_PRTC1_CASM_LEN                                        RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_PRTC1_SPP (RW) */
#define RBA_REG_ERAY_PRTC1_SPP_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_PRTC1_SPP_LEN                                         RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_PRTC1_BRP (RW) */
#define RBA_REG_ERAY_PRTC1_BRP_POS                                         RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_PRTC1_BRP_LEN                                         RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_PRTC1_RXW (RW) */
#define RBA_REG_ERAY_PRTC1_RXW_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_PRTC1_RXW_LEN                                         RBA_REG_ERAY_UL(9)

/* RBA_REG_ERAY_PRTC1_RWP (RW) */
#define RBA_REG_ERAY_PRTC1_RWP_POS                                         RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_PRTC1_RWP_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_PRTC2_RXI (RW) */
#define RBA_REG_ERAY_PRTC2_RXI_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_PRTC2_RXI_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_PRTC2_RXL (RW) */
#define RBA_REG_ERAY_PRTC2_RXL_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_PRTC2_RXL_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_PRTC2_TXI (RW) */
#define RBA_REG_ERAY_PRTC2_TXI_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_PRTC2_TXI_LEN                                         RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_PRTC2_TXL (RW) */
#define RBA_REG_ERAY_PRTC2_TXL_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_PRTC2_TXL_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_MHDC_SFDL (RW) */
#define RBA_REG_ERAY_MHDC_SFDL_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MHDC_SFDL_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_MHDC_SLT (RW) */
#define RBA_REG_ERAY_MHDC_SLT_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MHDC_SLT_LEN                                          RBA_REG_ERAY_UL(13)

/* RBA_REG_ERAY_GTUC01_UT (RW) */
#define RBA_REG_ERAY_GTUC01_UT_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC01_UT_LEN                                         RBA_REG_ERAY_UL(20)

/* RBA_REG_ERAY_GTUC02_MPC (RW) */
#define RBA_REG_ERAY_GTUC02_MPC_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC02_MPC_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_GTUC02_SNM (RW) */
#define RBA_REG_ERAY_GTUC02_SNM_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC02_SNM_LEN                                        RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_GTUC03_UIOA (RW) */
#define RBA_REG_ERAY_GTUC03_UIOA_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC03_UIOA_LEN                                       RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC03_UIOB (RW) */
#define RBA_REG_ERAY_GTUC03_UIOB_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_GTUC03_UIOB_LEN                                       RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC03_MIOA (RW) */
#define RBA_REG_ERAY_GTUC03_MIOA_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC03_MIOA_LEN                                       RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_GTUC03_MIOB (RW) */
#define RBA_REG_ERAY_GTUC03_MIOB_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_GTUC03_MIOB_LEN                                       RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_GTUC04_NIT (RW) */
#define RBA_REG_ERAY_GTUC04_NIT_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC04_NIT_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_GTUC04_OCS (RW) */
#define RBA_REG_ERAY_GTUC04_OCS_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC04_OCS_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_GTUC05_DCA (RW) */
#define RBA_REG_ERAY_GTUC05_DCA_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC05_DCA_LEN                                        RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC05_DCB (RW) */
#define RBA_REG_ERAY_GTUC05_DCB_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_GTUC05_DCB_LEN                                        RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC05_CDD (RW) */
#define RBA_REG_ERAY_GTUC05_CDD_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC05_CDD_LEN                                        RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_GTUC05_DEC (RW) */
#define RBA_REG_ERAY_GTUC05_DEC_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_GTUC05_DEC_LEN                                        RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC06_ASR (RW) */
#define RBA_REG_ERAY_GTUC06_ASR_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC06_ASR_LEN                                        RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_GTUC06_MOD (RW) */
#define RBA_REG_ERAY_GTUC06_MOD_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC06_MOD_LEN                                        RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_GTUC07_SSL (RW) */
#define RBA_REG_ERAY_GTUC07_SSL_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC07_SSL_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_GTUC07_NSS (RW) */
#define RBA_REG_ERAY_GTUC07_NSS_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC07_NSS_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_GTUC08_MSL (RW) */
#define RBA_REG_ERAY_GTUC08_MSL_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC08_MSL_LEN                                        RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_GTUC08_NMS (RW) */
#define RBA_REG_ERAY_GTUC08_NMS_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC08_NMS_LEN                                        RBA_REG_ERAY_UL(13)

/* RBA_REG_ERAY_GTUC09_APO (RW) */
#define RBA_REG_ERAY_GTUC09_APO_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC09_APO_LEN                                        RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_GTUC09_MAPO (RW) */
#define RBA_REG_ERAY_GTUC09_MAPO_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_GTUC09_MAPO_LEN                                       RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_GTUC09_DSI (RW) */
#define RBA_REG_ERAY_GTUC09_DSI_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC09_DSI_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_GTUC10_MOC (RW) */
#define RBA_REG_ERAY_GTUC10_MOC_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC10_MOC_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_GTUC10_MRC (RW) */
#define RBA_REG_ERAY_GTUC10_MRC_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC10_MRC_LEN                                        RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_GTUC11_EOCC (RW) */
#define RBA_REG_ERAY_GTUC11_EOCC_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC11_EOCC_LEN                                       RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_GTUC11_ERCC (RW) */
#define RBA_REG_ERAY_GTUC11_ERCC_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_GTUC11_ERCC_LEN                                       RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_GTUC11_EOC (RW) */
#define RBA_REG_ERAY_GTUC11_EOC_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC11_EOC_LEN                                        RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_GTUC11_ERC (RW) */
#define RBA_REG_ERAY_GTUC11_ERC_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_GTUC11_ERC_LEN                                        RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_CCSV_POCS (RH) */
#define RBA_REG_ERAY_CCSV_POCS_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CCSV_POCS_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_CCSV_FSI (RH) */
#define RBA_REG_ERAY_CCSV_FSI_POS                                          RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_CCSV_FSI_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_HRQ (RH) */
#define RBA_REG_ERAY_CCSV_HRQ_POS                                          RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_CCSV_HRQ_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_SLM (RH) */
#define RBA_REG_ERAY_CCSV_SLM_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_CCSV_SLM_LEN                                          RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_CCSV_CSNI (RH) */
#define RBA_REG_ERAY_CCSV_CSNI_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_CCSV_CSNI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_CSAI (RH) */
#define RBA_REG_ERAY_CCSV_CSAI_POS                                         RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_CCSV_CSAI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_CSI (RH) */
#define RBA_REG_ERAY_CCSV_CSI_POS                                          RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_CCSV_CSI_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_WSV (RH) */
#define RBA_REG_ERAY_CCSV_WSV_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_CCSV_WSV_LEN                                          RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_CCSV_RCA (RH) */
#define RBA_REG_ERAY_CCSV_RCA_POS                                          RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_CCSV_RCA_LEN                                          RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_CCSV_PSL (RH) */
#define RBA_REG_ERAY_CCSV_PSL_POS                                          RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_CCSV_PSL_LEN                                          RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_CCEV_CCFC (RH) */
#define RBA_REG_ERAY_CCEV_CCFC_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CCEV_CCFC_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_CCEV_ERRM (RH) */
#define RBA_REG_ERAY_CCEV_ERRM_POS                                         RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_CCEV_ERRM_LEN                                         RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_CCEV_PTAC (RH) */
#define RBA_REG_ERAY_CCEV_PTAC_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_CCEV_PTAC_LEN                                         RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_SCV_SCCA (RH) */
#define RBA_REG_ERAY_SCV_SCCA_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SCV_SCCA_LEN                                          RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_SCV_SCCB (RH) */
#define RBA_REG_ERAY_SCV_SCCB_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SCV_SCCB_LEN                                          RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_MTCCV_MTV (RH) */
#define RBA_REG_ERAY_MTCCV_MTV_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MTCCV_MTV_LEN                                         RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_MTCCV_CCV (RH) */
#define RBA_REG_ERAY_MTCCV_CCV_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MTCCV_CCV_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_RCV_RCV (RH) */
#define RBA_REG_ERAY_RCV_RCV_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RCV_RCV_LEN                                           RBA_REG_ERAY_UL(12)

/* RBA_REG_ERAY_OCV_OCV (RH) */
#define RBA_REG_ERAY_OCV_OCV_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OCV_OCV_LEN                                           RBA_REG_ERAY_UL(19)

/* RBA_REG_ERAY_SFS_VSAE (RH) */
#define RBA_REG_ERAY_SFS_VSAE_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SFS_VSAE_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SFS_VSAO (RH) */
#define RBA_REG_ERAY_SFS_VSAO_POS                                          RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SFS_VSAO_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SFS_VSBE (RH) */
#define RBA_REG_ERAY_SFS_VSBE_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SFS_VSBE_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SFS_VSBO (RH) */
#define RBA_REG_ERAY_SFS_VSBO_POS                                          RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SFS_VSBO_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SFS_MOCS (RH) */
#define RBA_REG_ERAY_SFS_MOCS_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SFS_MOCS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SFS_OCLR (RH) */
#define RBA_REG_ERAY_SFS_OCLR_POS                                          RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SFS_OCLR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SFS_MRCS (RH) */
#define RBA_REG_ERAY_SFS_MRCS_POS                                          RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_SFS_MRCS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SFS_RCLR (RH) */
#define RBA_REG_ERAY_SFS_RCLR_POS                                          RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_SFS_RCLR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SESA (RH) */
#define RBA_REG_ERAY_SWNIT_SESA_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SWNIT_SESA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SBSA (RH) */
#define RBA_REG_ERAY_SWNIT_SBSA_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SWNIT_SBSA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_TCSA (RH) */
#define RBA_REG_ERAY_SWNIT_TCSA_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SWNIT_TCSA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SESB (RH) */
#define RBA_REG_ERAY_SWNIT_SESB_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SWNIT_SESB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SBSB (RH) */
#define RBA_REG_ERAY_SWNIT_SBSB_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SWNIT_SBSB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_TCSB (RH) */
#define RBA_REG_ERAY_SWNIT_TCSB_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SWNIT_TCSB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_MTSA (RH) */
#define RBA_REG_ERAY_SWNIT_MTSA_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SWNIT_MTSA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_MTSB (RH) */
#define RBA_REG_ERAY_SWNIT_MTSB_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SWNIT_MTSB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SENA (RH) */
#define RBA_REG_ERAY_SWNIT_SENA_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SWNIT_SENA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SBNA (RH) */
#define RBA_REG_ERAY_SWNIT_SBNA_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SWNIT_SBNA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SENB (RH) */
#define RBA_REG_ERAY_SWNIT_SENB_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SWNIT_SENB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SBNB (RH) */
#define RBA_REG_ERAY_SWNIT_SBNB_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SWNIT_SBNB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_VFRA (RWH) */
#define RBA_REG_ERAY_ACS_VFRA_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ACS_VFRA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_SEDA (RWH) */
#define RBA_REG_ERAY_ACS_SEDA_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_ACS_SEDA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_CEDA (RWH) */
#define RBA_REG_ERAY_ACS_CEDA_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_ACS_CEDA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_CIA (RWH) */
#define RBA_REG_ERAY_ACS_CIA_POS                                           RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_ACS_CIA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_SBVA (RWH) */
#define RBA_REG_ERAY_ACS_SBVA_POS                                          RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_ACS_SBVA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_VFRB (RWH) */
#define RBA_REG_ERAY_ACS_VFRB_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_ACS_VFRB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_SEDB (RWH) */
#define RBA_REG_ERAY_ACS_SEDB_POS                                          RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_ACS_SEDB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_CEDB (RWH) */
#define RBA_REG_ERAY_ACS_CEDB_POS                                          RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_ACS_CEDB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_CIB (RWH) */
#define RBA_REG_ERAY_ACS_CIB_POS                                           RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_ACS_CIB_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_SBVB (RWH) */
#define RBA_REG_ERAY_ACS_SBVB_POS                                          RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_ACS_SBVB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID01_EID (RH) */
#define RBA_REG_ERAY_ESID01_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID01_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID01_RXEA (RH) */
#define RBA_REG_ERAY_ESID01_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID01_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID01_RXEB (RH) */
#define RBA_REG_ERAY_ESID01_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID01_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID02_EID (RH) */
#define RBA_REG_ERAY_ESID02_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID02_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID02_RXEA (RH) */
#define RBA_REG_ERAY_ESID02_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID02_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID02_RXEB (RH) */
#define RBA_REG_ERAY_ESID02_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID02_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID03_EID (RH) */
#define RBA_REG_ERAY_ESID03_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID03_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID03_RXEA (RH) */
#define RBA_REG_ERAY_ESID03_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID03_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID03_RXEB (RH) */
#define RBA_REG_ERAY_ESID03_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID03_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID04_EID (RH) */
#define RBA_REG_ERAY_ESID04_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID04_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID04_RXEA (RH) */
#define RBA_REG_ERAY_ESID04_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID04_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID04_RXEB (RH) */
#define RBA_REG_ERAY_ESID04_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID04_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID05_EID (RH) */
#define RBA_REG_ERAY_ESID05_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID05_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID05_RXEA (RH) */
#define RBA_REG_ERAY_ESID05_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID05_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID05_RXEB (RH) */
#define RBA_REG_ERAY_ESID05_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID05_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID06_EID (RH) */
#define RBA_REG_ERAY_ESID06_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID06_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID06_RXEA (RH) */
#define RBA_REG_ERAY_ESID06_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID06_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID06_RXEB (RH) */
#define RBA_REG_ERAY_ESID06_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID06_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID07_EID (RH) */
#define RBA_REG_ERAY_ESID07_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID07_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID07_RXEA (RH) */
#define RBA_REG_ERAY_ESID07_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID07_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID07_RXEB (RH) */
#define RBA_REG_ERAY_ESID07_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID07_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID08_EID (RH) */
#define RBA_REG_ERAY_ESID08_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID08_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID08_RXEA (RH) */
#define RBA_REG_ERAY_ESID08_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID08_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID08_RXEB (RH) */
#define RBA_REG_ERAY_ESID08_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID08_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID09_EID (RH) */
#define RBA_REG_ERAY_ESID09_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID09_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID09_RXEA (RH) */
#define RBA_REG_ERAY_ESID09_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID09_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID09_RXEB (RH) */
#define RBA_REG_ERAY_ESID09_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID09_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID10_EID (RH) */
#define RBA_REG_ERAY_ESID10_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID10_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID10_RXEA (RH) */
#define RBA_REG_ERAY_ESID10_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID10_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID10_RXEB (RH) */
#define RBA_REG_ERAY_ESID10_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID10_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID11_EID (RH) */
#define RBA_REG_ERAY_ESID11_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID11_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID11_RXEA (RH) */
#define RBA_REG_ERAY_ESID11_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID11_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID11_RXEB (RH) */
#define RBA_REG_ERAY_ESID11_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID11_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID12_EID (RH) */
#define RBA_REG_ERAY_ESID12_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID12_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID12_RXEA (RH) */
#define RBA_REG_ERAY_ESID12_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID12_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID12_RXEB (RH) */
#define RBA_REG_ERAY_ESID12_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID12_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID13_EID (RH) */
#define RBA_REG_ERAY_ESID13_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID13_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID13_RXEA (RH) */
#define RBA_REG_ERAY_ESID13_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID13_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID13_RXEB (RH) */
#define RBA_REG_ERAY_ESID13_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID13_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID14_EID (RH) */
#define RBA_REG_ERAY_ESID14_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID14_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID14_RXEA (RH) */
#define RBA_REG_ERAY_ESID14_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID14_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID14_RXEB (RH) */
#define RBA_REG_ERAY_ESID14_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID14_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID15_EID (RH) */
#define RBA_REG_ERAY_ESID15_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID15_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID15_RXEA (RH) */
#define RBA_REG_ERAY_ESID15_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID15_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID15_RXEB (RH) */
#define RBA_REG_ERAY_ESID15_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID15_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID01_OID (RH) */
#define RBA_REG_ERAY_OSID01_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID01_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID01_RXOA (RH) */
#define RBA_REG_ERAY_OSID01_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID01_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID01_RXOB (RH) */
#define RBA_REG_ERAY_OSID01_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID01_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID02_OID (RH) */
#define RBA_REG_ERAY_OSID02_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID02_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID02_RXOA (RH) */
#define RBA_REG_ERAY_OSID02_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID02_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID02_RXOB (RH) */
#define RBA_REG_ERAY_OSID02_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID02_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID03_OID (RH) */
#define RBA_REG_ERAY_OSID03_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID03_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID03_RXOA (RH) */
#define RBA_REG_ERAY_OSID03_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID03_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID03_RXOB (RH) */
#define RBA_REG_ERAY_OSID03_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID03_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID04_OID (RH) */
#define RBA_REG_ERAY_OSID04_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID04_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID04_RXOA (RH) */
#define RBA_REG_ERAY_OSID04_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID04_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID04_RXOB (RH) */
#define RBA_REG_ERAY_OSID04_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID04_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID05_OID (RH) */
#define RBA_REG_ERAY_OSID05_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID05_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID05_RXOA (RH) */
#define RBA_REG_ERAY_OSID05_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID05_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID05_RXOB (RH) */
#define RBA_REG_ERAY_OSID05_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID05_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID06_OID (RH) */
#define RBA_REG_ERAY_OSID06_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID06_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID06_RXOA (RH) */
#define RBA_REG_ERAY_OSID06_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID06_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID06_RXOB (RH) */
#define RBA_REG_ERAY_OSID06_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID06_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID07_OID (RH) */
#define RBA_REG_ERAY_OSID07_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID07_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID07_RXOA (RH) */
#define RBA_REG_ERAY_OSID07_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID07_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID07_RXOB (RH) */
#define RBA_REG_ERAY_OSID07_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID07_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID08_OID (RH) */
#define RBA_REG_ERAY_OSID08_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID08_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID08_RXOA (RH) */
#define RBA_REG_ERAY_OSID08_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID08_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID08_RXOB (RH) */
#define RBA_REG_ERAY_OSID08_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID08_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID09_OID (RH) */
#define RBA_REG_ERAY_OSID09_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID09_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID09_RXOA (RH) */
#define RBA_REG_ERAY_OSID09_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID09_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID09_RXOB (RH) */
#define RBA_REG_ERAY_OSID09_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID09_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID10_OID (RH) */
#define RBA_REG_ERAY_OSID10_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID10_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID10_RXOA (RH) */
#define RBA_REG_ERAY_OSID10_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID10_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID10_RXOB (RH) */
#define RBA_REG_ERAY_OSID10_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID10_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID11_OID (RH) */
#define RBA_REG_ERAY_OSID11_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID11_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID11_RXOA (RH) */
#define RBA_REG_ERAY_OSID11_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID11_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID11_RXOB (RH) */
#define RBA_REG_ERAY_OSID11_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID11_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID12_OID (RH) */
#define RBA_REG_ERAY_OSID12_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID12_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID12_RXOA (RH) */
#define RBA_REG_ERAY_OSID12_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID12_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID12_RXOB (RH) */
#define RBA_REG_ERAY_OSID12_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID12_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID13_OID (RH) */
#define RBA_REG_ERAY_OSID13_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID13_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID13_RXOA (RH) */
#define RBA_REG_ERAY_OSID13_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID13_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID13_RXOB (RH) */
#define RBA_REG_ERAY_OSID13_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID13_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID14_OID (RH) */
#define RBA_REG_ERAY_OSID14_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID14_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID14_RXOA (RH) */
#define RBA_REG_ERAY_OSID14_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID14_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID14_RXOB (RH) */
#define RBA_REG_ERAY_OSID14_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID14_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID15_OID (RH) */
#define RBA_REG_ERAY_OSID15_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID15_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID15_RXOA (RH) */
#define RBA_REG_ERAY_OSID15_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID15_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID15_RXOB (RH) */
#define RBA_REG_ERAY_OSID15_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID15_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NMV1_NM (RH) */
#define RBA_REG_ERAY_NMV1_NM_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NMV1_NM_LEN                                           RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_NMV2_NM (RH) */
#define RBA_REG_ERAY_NMV2_NM_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NMV2_NM_LEN                                           RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_NMV3_NM (RH) */
#define RBA_REG_ERAY_NMV3_NM_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NMV3_NM_LEN                                           RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_MRC_FDB (RW) */
#define RBA_REG_ERAY_MRC_FDB_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MRC_FDB_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MRC_FFB (RW) */
#define RBA_REG_ERAY_MRC_FFB_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MRC_FFB_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MRC_LCB (RW) */
#define RBA_REG_ERAY_MRC_LCB_POS                                           RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MRC_LCB_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MRC_SEC (RW) */
#define RBA_REG_ERAY_MRC_SEC_POS                                           RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MRC_SEC_LEN                                           RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_MRC_SPLM (RW) */
#define RBA_REG_ERAY_MRC_SPLM_POS                                          RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MRC_SPLM_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FRF_CH (RW) */
#define RBA_REG_ERAY_FRF_CH_POS                                            RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_FRF_CH_LEN                                            RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_FRF_FID (RW) */
#define RBA_REG_ERAY_FRF_FID_POS                                           RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_FRF_FID_LEN                                           RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_FRF_CYF (RW) */
#define RBA_REG_ERAY_FRF_CYF_POS                                           RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_FRF_CYF_LEN                                           RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_FRF_RSS (RW) */
#define RBA_REG_ERAY_FRF_RSS_POS                                           RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_FRF_RSS_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FRF_RNF (RW) */
#define RBA_REG_ERAY_FRF_RNF_POS                                           RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_FRF_RNF_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FRFM_MFID (RW) */
#define RBA_REG_ERAY_FRFM_MFID_POS                                         RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_FRFM_MFID_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_FCL_CL (RW) */
#define RBA_REG_ERAY_FCL_CL_POS                                            RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_FCL_CL_LEN                                            RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MHDS_EIBF (RWH) */
#define RBA_REG_ERAY_MHDS_EIBF_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MHDS_EIBF_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_EOBF (RWH) */
#define RBA_REG_ERAY_MHDS_EOBF_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MHDS_EOBF_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_EMR (RWH) */
#define RBA_REG_ERAY_MHDS_EMR_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MHDS_EMR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_ETBF1 (RWH) */
#define RBA_REG_ERAY_MHDS_ETBF1_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MHDS_ETBF1_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_ETBF2 (RWH) */
#define RBA_REG_ERAY_MHDS_ETBF2_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MHDS_ETBF2_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_FMBD (RWH) */
#define RBA_REG_ERAY_MHDS_FMBD_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MHDS_FMBD_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_MFMB (RWH) */
#define RBA_REG_ERAY_MHDS_MFMB_POS                                         RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MHDS_MFMB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_CRAM (RH) */
#define RBA_REG_ERAY_MHDS_CRAM_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MHDS_CRAM_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_FMB (RH) */
#define RBA_REG_ERAY_MHDS_FMB_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MHDS_FMB_LEN                                          RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_MHDS_MBT (RH) */
#define RBA_REG_ERAY_MHDS_MBT_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MHDS_MBT_LEN                                          RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_MHDS_MBU (RH) */
#define RBA_REG_ERAY_MHDS_MBU_POS                                          RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MHDS_MBU_LEN                                          RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_LDTS_LDTA (RH) */
#define RBA_REG_ERAY_LDTS_LDTA_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_LDTS_LDTA_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_LDTS_LDTB (RH) */
#define RBA_REG_ERAY_LDTS_LDTB_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_LDTS_LDTB_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_FSR_RFNE (RH) */
#define RBA_REG_ERAY_FSR_RFNE_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_FSR_RFNE_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FSR_RFCL (RH) */
#define RBA_REG_ERAY_FSR_RFCL_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_FSR_RFCL_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FSR_RFO (RH) */
#define RBA_REG_ERAY_FSR_RFO_POS                                           RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_FSR_RFO_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FSR_RFFL (RH) */
#define RBA_REG_ERAY_FSR_RFFL_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_FSR_RFFL_LEN                                          RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MHDF_SNUA (RWH) */
#define RBA_REG_ERAY_MHDF_SNUA_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MHDF_SNUA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_SNUB (RWH) */
#define RBA_REG_ERAY_MHDF_SNUB_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MHDF_SNUB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_FNFA (RWH) */
#define RBA_REG_ERAY_MHDF_FNFA_POS                                         RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MHDF_FNFA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_FNFB (RWH) */
#define RBA_REG_ERAY_MHDF_FNFB_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MHDF_FNFB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_TBFA (RWH) */
#define RBA_REG_ERAY_MHDF_TBFA_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MHDF_TBFA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_TBFB (RWH) */
#define RBA_REG_ERAY_MHDF_TBFB_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MHDF_TBFB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_TNSA (RWH) */
#define RBA_REG_ERAY_MHDF_TNSA_POS                                         RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MHDF_TNSA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_TNSB (RWH) */
#define RBA_REG_ERAY_MHDF_TNSB_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MHDF_TNSB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_WAHP (RWH) */
#define RBA_REG_ERAY_MHDF_WAHP_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MHDF_WAHP_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR0 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR0_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_TXRQ1_TXR0_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR1 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR1_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_TXRQ1_TXR1_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR2 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR2_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_TXRQ1_TXR2_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR3 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR3_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_TXRQ1_TXR3_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR4 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR4_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_TXRQ1_TXR4_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR5 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR5_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_TXRQ1_TXR5_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR6 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR6_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_TXRQ1_TXR6_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR7 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR7_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_TXRQ1_TXR7_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR8 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR8_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_TXRQ1_TXR8_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR9 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR9_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_TXRQ1_TXR9_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR10 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR10_POS                                       RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_TXRQ1_TXR10_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR11 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR11_POS                                       RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_TXRQ1_TXR11_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR12 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR12_POS                                       RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_TXRQ1_TXR12_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR13 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR13_POS                                       RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_TXRQ1_TXR13_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR14 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR14_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_TXRQ1_TXR14_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR15 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR15_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_TXRQ1_TXR15_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR16 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR16_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_TXRQ1_TXR16_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR17 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR17_POS                                       RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_TXRQ1_TXR17_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR18 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR18_POS                                       RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_TXRQ1_TXR18_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR19 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR19_POS                                       RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_TXRQ1_TXR19_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR20 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR20_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_TXRQ1_TXR20_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR21 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR21_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_TXRQ1_TXR21_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR22 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR22_POS                                       RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_TXRQ1_TXR22_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR23 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR23_POS                                       RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_TXRQ1_TXR23_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR24 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR24_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_TXRQ1_TXR24_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR25 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR25_POS                                       RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_TXRQ1_TXR25_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR26 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR26_POS                                       RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_TXRQ1_TXR26_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR27 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR27_POS                                       RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_TXRQ1_TXR27_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR28 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR28_POS                                       RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_TXRQ1_TXR28_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR29 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR29_POS                                       RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_TXRQ1_TXR29_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR30 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR30_POS                                       RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_TXRQ1_TXR30_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ1_TXR31 (RH) */
#define RBA_REG_ERAY_TXRQ1_TXR31_POS                                       RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_TXRQ1_TXR31_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR32 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR32_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_TXRQ2_TXR32_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR33 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR33_POS                                       RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_TXRQ2_TXR33_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR34 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR34_POS                                       RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_TXRQ2_TXR34_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR35 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR35_POS                                       RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_TXRQ2_TXR35_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR36 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR36_POS                                       RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_TXRQ2_TXR36_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR37 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR37_POS                                       RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_TXRQ2_TXR37_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR38 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR38_POS                                       RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_TXRQ2_TXR38_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR39 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR39_POS                                       RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_TXRQ2_TXR39_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR40 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR40_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_TXRQ2_TXR40_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR41 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR41_POS                                       RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_TXRQ2_TXR41_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR42 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR42_POS                                       RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_TXRQ2_TXR42_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR43 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR43_POS                                       RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_TXRQ2_TXR43_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR44 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR44_POS                                       RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_TXRQ2_TXR44_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR45 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR45_POS                                       RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_TXRQ2_TXR45_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR46 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR46_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_TXRQ2_TXR46_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR47 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR47_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_TXRQ2_TXR47_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR48 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR48_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_TXRQ2_TXR48_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR49 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR49_POS                                       RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_TXRQ2_TXR49_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR50 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR50_POS                                       RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_TXRQ2_TXR50_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR51 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR51_POS                                       RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_TXRQ2_TXR51_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR52 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR52_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_TXRQ2_TXR52_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR53 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR53_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_TXRQ2_TXR53_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR54 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR54_POS                                       RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_TXRQ2_TXR54_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR55 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR55_POS                                       RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_TXRQ2_TXR55_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR56 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR56_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_TXRQ2_TXR56_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR57 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR57_POS                                       RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_TXRQ2_TXR57_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR58 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR58_POS                                       RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_TXRQ2_TXR58_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR59 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR59_POS                                       RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_TXRQ2_TXR59_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR60 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR60_POS                                       RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_TXRQ2_TXR60_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR61 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR61_POS                                       RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_TXRQ2_TXR61_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR62 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR62_POS                                       RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_TXRQ2_TXR62_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ2_TXR63 (RH) */
#define RBA_REG_ERAY_TXRQ2_TXR63_POS                                       RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_TXRQ2_TXR63_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR64 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR64_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_TXRQ3_TXR64_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR65 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR65_POS                                       RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_TXRQ3_TXR65_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR66 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR66_POS                                       RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_TXRQ3_TXR66_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR67 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR67_POS                                       RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_TXRQ3_TXR67_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR68 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR68_POS                                       RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_TXRQ3_TXR68_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR69 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR69_POS                                       RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_TXRQ3_TXR69_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR70 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR70_POS                                       RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_TXRQ3_TXR70_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR71 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR71_POS                                       RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_TXRQ3_TXR71_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR72 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR72_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_TXRQ3_TXR72_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR73 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR73_POS                                       RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_TXRQ3_TXR73_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR74 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR74_POS                                       RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_TXRQ3_TXR74_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR75 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR75_POS                                       RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_TXRQ3_TXR75_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR76 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR76_POS                                       RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_TXRQ3_TXR76_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR77 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR77_POS                                       RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_TXRQ3_TXR77_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR78 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR78_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_TXRQ3_TXR78_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR79 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR79_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_TXRQ3_TXR79_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR80 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR80_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_TXRQ3_TXR80_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR81 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR81_POS                                       RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_TXRQ3_TXR81_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR82 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR82_POS                                       RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_TXRQ3_TXR82_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR83 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR83_POS                                       RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_TXRQ3_TXR83_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR84 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR84_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_TXRQ3_TXR84_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR85 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR85_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_TXRQ3_TXR85_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR86 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR86_POS                                       RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_TXRQ3_TXR86_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR87 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR87_POS                                       RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_TXRQ3_TXR87_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR88 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR88_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_TXRQ3_TXR88_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR89 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR89_POS                                       RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_TXRQ3_TXR89_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR90 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR90_POS                                       RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_TXRQ3_TXR90_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR91 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR91_POS                                       RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_TXRQ3_TXR91_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR92 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR92_POS                                       RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_TXRQ3_TXR92_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR93 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR93_POS                                       RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_TXRQ3_TXR93_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR94 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR94_POS                                       RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_TXRQ3_TXR94_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ3_TXR95 (RH) */
#define RBA_REG_ERAY_TXRQ3_TXR95_POS                                       RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_TXRQ3_TXR95_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR96 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR96_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_TXRQ4_TXR96_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR97 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR97_POS                                       RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_TXRQ4_TXR97_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR98 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR98_POS                                       RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_TXRQ4_TXR98_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR99 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR99_POS                                       RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_TXRQ4_TXR99_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR100 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR100_POS                                      RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_TXRQ4_TXR100_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR101 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR101_POS                                      RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_TXRQ4_TXR101_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR102 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR102_POS                                      RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_TXRQ4_TXR102_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR103 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR103_POS                                      RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_TXRQ4_TXR103_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR104 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR104_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_TXRQ4_TXR104_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR105 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR105_POS                                      RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_TXRQ4_TXR105_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR106 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR106_POS                                      RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_TXRQ4_TXR106_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR107 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR107_POS                                      RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_TXRQ4_TXR107_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR108 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR108_POS                                      RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_TXRQ4_TXR108_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR109 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR109_POS                                      RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_TXRQ4_TXR109_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR110 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR110_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_TXRQ4_TXR110_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR111 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR111_POS                                      RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_TXRQ4_TXR111_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR112 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR112_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_TXRQ4_TXR112_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR113 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR113_POS                                      RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_TXRQ4_TXR113_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR114 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR114_POS                                      RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_TXRQ4_TXR114_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR115 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR115_POS                                      RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_TXRQ4_TXR115_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR116 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR116_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_TXRQ4_TXR116_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR117 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR117_POS                                      RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_TXRQ4_TXR117_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR118 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR118_POS                                      RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_TXRQ4_TXR118_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR119 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR119_POS                                      RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_TXRQ4_TXR119_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR120 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR120_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_TXRQ4_TXR120_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR121 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR121_POS                                      RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_TXRQ4_TXR121_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR122 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR122_POS                                      RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_TXRQ4_TXR122_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR123 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR123_POS                                      RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_TXRQ4_TXR123_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR124 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR124_POS                                      RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_TXRQ4_TXR124_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR125 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR125_POS                                      RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_TXRQ4_TXR125_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR126 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR126_POS                                      RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_TXRQ4_TXR126_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TXRQ4_TXR127 (RH) */
#define RBA_REG_ERAY_TXRQ4_TXR127_POS                                      RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_TXRQ4_TXR127_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND0 (RH) */
#define RBA_REG_ERAY_NDAT1_ND0_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NDAT1_ND0_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND1 (RH) */
#define RBA_REG_ERAY_NDAT1_ND1_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_NDAT1_ND1_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND2 (RH) */
#define RBA_REG_ERAY_NDAT1_ND2_POS                                         RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_NDAT1_ND2_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND3 (RH) */
#define RBA_REG_ERAY_NDAT1_ND3_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_NDAT1_ND3_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND4 (RH) */
#define RBA_REG_ERAY_NDAT1_ND4_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_NDAT1_ND4_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND5 (RH) */
#define RBA_REG_ERAY_NDAT1_ND5_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_NDAT1_ND5_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND6 (RH) */
#define RBA_REG_ERAY_NDAT1_ND6_POS                                         RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_NDAT1_ND6_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND7 (RH) */
#define RBA_REG_ERAY_NDAT1_ND7_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_NDAT1_ND7_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND8 (RH) */
#define RBA_REG_ERAY_NDAT1_ND8_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_NDAT1_ND8_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND9 (RH) */
#define RBA_REG_ERAY_NDAT1_ND9_POS                                         RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_NDAT1_ND9_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND10 (RH) */
#define RBA_REG_ERAY_NDAT1_ND10_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_NDAT1_ND10_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND11 (RH) */
#define RBA_REG_ERAY_NDAT1_ND11_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_NDAT1_ND11_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND12 (RH) */
#define RBA_REG_ERAY_NDAT1_ND12_POS                                        RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_NDAT1_ND12_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND13 (RH) */
#define RBA_REG_ERAY_NDAT1_ND13_POS                                        RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_NDAT1_ND13_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND14 (RH) */
#define RBA_REG_ERAY_NDAT1_ND14_POS                                        RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_NDAT1_ND14_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND15 (RH) */
#define RBA_REG_ERAY_NDAT1_ND15_POS                                        RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_NDAT1_ND15_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND16 (RH) */
#define RBA_REG_ERAY_NDAT1_ND16_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_NDAT1_ND16_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND17 (RH) */
#define RBA_REG_ERAY_NDAT1_ND17_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_NDAT1_ND17_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND18 (RH) */
#define RBA_REG_ERAY_NDAT1_ND18_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_NDAT1_ND18_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND19 (RH) */
#define RBA_REG_ERAY_NDAT1_ND19_POS                                        RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_NDAT1_ND19_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND20 (RH) */
#define RBA_REG_ERAY_NDAT1_ND20_POS                                        RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_NDAT1_ND20_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND21 (RH) */
#define RBA_REG_ERAY_NDAT1_ND21_POS                                        RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_NDAT1_ND21_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND22 (RH) */
#define RBA_REG_ERAY_NDAT1_ND22_POS                                        RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_NDAT1_ND22_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND23 (RH) */
#define RBA_REG_ERAY_NDAT1_ND23_POS                                        RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_NDAT1_ND23_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND24 (RH) */
#define RBA_REG_ERAY_NDAT1_ND24_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_NDAT1_ND24_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND25 (RH) */
#define RBA_REG_ERAY_NDAT1_ND25_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_NDAT1_ND25_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND26 (RH) */
#define RBA_REG_ERAY_NDAT1_ND26_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_NDAT1_ND26_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND27 (RH) */
#define RBA_REG_ERAY_NDAT1_ND27_POS                                        RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_NDAT1_ND27_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND28 (RH) */
#define RBA_REG_ERAY_NDAT1_ND28_POS                                        RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_NDAT1_ND28_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND29 (RH) */
#define RBA_REG_ERAY_NDAT1_ND29_POS                                        RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_NDAT1_ND29_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND30 (RH) */
#define RBA_REG_ERAY_NDAT1_ND30_POS                                        RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_NDAT1_ND30_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT1_ND31 (RH) */
#define RBA_REG_ERAY_NDAT1_ND31_POS                                        RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_NDAT1_ND31_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND32 (RH) */
#define RBA_REG_ERAY_NDAT2_ND32_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NDAT2_ND32_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND33 (RH) */
#define RBA_REG_ERAY_NDAT2_ND33_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_NDAT2_ND33_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND34 (RH) */
#define RBA_REG_ERAY_NDAT2_ND34_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_NDAT2_ND34_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND35 (RH) */
#define RBA_REG_ERAY_NDAT2_ND35_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_NDAT2_ND35_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND36 (RH) */
#define RBA_REG_ERAY_NDAT2_ND36_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_NDAT2_ND36_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND37 (RH) */
#define RBA_REG_ERAY_NDAT2_ND37_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_NDAT2_ND37_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND38 (RH) */
#define RBA_REG_ERAY_NDAT2_ND38_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_NDAT2_ND38_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND39 (RH) */
#define RBA_REG_ERAY_NDAT2_ND39_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_NDAT2_ND39_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND40 (RH) */
#define RBA_REG_ERAY_NDAT2_ND40_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_NDAT2_ND40_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND41 (RH) */
#define RBA_REG_ERAY_NDAT2_ND41_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_NDAT2_ND41_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND42 (RH) */
#define RBA_REG_ERAY_NDAT2_ND42_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_NDAT2_ND42_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND43 (RH) */
#define RBA_REG_ERAY_NDAT2_ND43_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_NDAT2_ND43_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND44 (RH) */
#define RBA_REG_ERAY_NDAT2_ND44_POS                                        RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_NDAT2_ND44_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND45 (RH) */
#define RBA_REG_ERAY_NDAT2_ND45_POS                                        RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_NDAT2_ND45_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND46 (RH) */
#define RBA_REG_ERAY_NDAT2_ND46_POS                                        RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_NDAT2_ND46_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND47 (RH) */
#define RBA_REG_ERAY_NDAT2_ND47_POS                                        RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_NDAT2_ND47_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND48 (RH) */
#define RBA_REG_ERAY_NDAT2_ND48_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_NDAT2_ND48_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND49 (RH) */
#define RBA_REG_ERAY_NDAT2_ND49_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_NDAT2_ND49_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND50 (RH) */
#define RBA_REG_ERAY_NDAT2_ND50_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_NDAT2_ND50_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND51 (RH) */
#define RBA_REG_ERAY_NDAT2_ND51_POS                                        RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_NDAT2_ND51_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND52 (RH) */
#define RBA_REG_ERAY_NDAT2_ND52_POS                                        RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_NDAT2_ND52_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND53 (RH) */
#define RBA_REG_ERAY_NDAT2_ND53_POS                                        RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_NDAT2_ND53_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND54 (RH) */
#define RBA_REG_ERAY_NDAT2_ND54_POS                                        RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_NDAT2_ND54_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND55 (RH) */
#define RBA_REG_ERAY_NDAT2_ND55_POS                                        RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_NDAT2_ND55_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND56 (RH) */
#define RBA_REG_ERAY_NDAT2_ND56_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_NDAT2_ND56_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND57 (RH) */
#define RBA_REG_ERAY_NDAT2_ND57_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_NDAT2_ND57_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND58 (RH) */
#define RBA_REG_ERAY_NDAT2_ND58_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_NDAT2_ND58_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND59 (RH) */
#define RBA_REG_ERAY_NDAT2_ND59_POS                                        RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_NDAT2_ND59_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND60 (RH) */
#define RBA_REG_ERAY_NDAT2_ND60_POS                                        RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_NDAT2_ND60_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND61 (RH) */
#define RBA_REG_ERAY_NDAT2_ND61_POS                                        RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_NDAT2_ND61_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND62 (RH) */
#define RBA_REG_ERAY_NDAT2_ND62_POS                                        RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_NDAT2_ND62_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT2_ND63 (RH) */
#define RBA_REG_ERAY_NDAT2_ND63_POS                                        RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_NDAT2_ND63_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND64 (RH) */
#define RBA_REG_ERAY_NDAT3_ND64_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NDAT3_ND64_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND65 (RH) */
#define RBA_REG_ERAY_NDAT3_ND65_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_NDAT3_ND65_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND66 (RH) */
#define RBA_REG_ERAY_NDAT3_ND66_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_NDAT3_ND66_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND67 (RH) */
#define RBA_REG_ERAY_NDAT3_ND67_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_NDAT3_ND67_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND68 (RH) */
#define RBA_REG_ERAY_NDAT3_ND68_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_NDAT3_ND68_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND69 (RH) */
#define RBA_REG_ERAY_NDAT3_ND69_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_NDAT3_ND69_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND70 (RH) */
#define RBA_REG_ERAY_NDAT3_ND70_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_NDAT3_ND70_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND71 (RH) */
#define RBA_REG_ERAY_NDAT3_ND71_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_NDAT3_ND71_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND72 (RH) */
#define RBA_REG_ERAY_NDAT3_ND72_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_NDAT3_ND72_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND73 (RH) */
#define RBA_REG_ERAY_NDAT3_ND73_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_NDAT3_ND73_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND74 (RH) */
#define RBA_REG_ERAY_NDAT3_ND74_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_NDAT3_ND74_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND75 (RH) */
#define RBA_REG_ERAY_NDAT3_ND75_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_NDAT3_ND75_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND76 (RH) */
#define RBA_REG_ERAY_NDAT3_ND76_POS                                        RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_NDAT3_ND76_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND77 (RH) */
#define RBA_REG_ERAY_NDAT3_ND77_POS                                        RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_NDAT3_ND77_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND78 (RH) */
#define RBA_REG_ERAY_NDAT3_ND78_POS                                        RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_NDAT3_ND78_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND79 (RH) */
#define RBA_REG_ERAY_NDAT3_ND79_POS                                        RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_NDAT3_ND79_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND80 (RH) */
#define RBA_REG_ERAY_NDAT3_ND80_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_NDAT3_ND80_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND81 (RH) */
#define RBA_REG_ERAY_NDAT3_ND81_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_NDAT3_ND81_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND82 (RH) */
#define RBA_REG_ERAY_NDAT3_ND82_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_NDAT3_ND82_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND83 (RH) */
#define RBA_REG_ERAY_NDAT3_ND83_POS                                        RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_NDAT3_ND83_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND84 (RH) */
#define RBA_REG_ERAY_NDAT3_ND84_POS                                        RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_NDAT3_ND84_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND85 (RH) */
#define RBA_REG_ERAY_NDAT3_ND85_POS                                        RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_NDAT3_ND85_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND86 (RH) */
#define RBA_REG_ERAY_NDAT3_ND86_POS                                        RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_NDAT3_ND86_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND87 (RH) */
#define RBA_REG_ERAY_NDAT3_ND87_POS                                        RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_NDAT3_ND87_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND88 (RH) */
#define RBA_REG_ERAY_NDAT3_ND88_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_NDAT3_ND88_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND89 (RH) */
#define RBA_REG_ERAY_NDAT3_ND89_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_NDAT3_ND89_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND90 (RH) */
#define RBA_REG_ERAY_NDAT3_ND90_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_NDAT3_ND90_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND91 (RH) */
#define RBA_REG_ERAY_NDAT3_ND91_POS                                        RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_NDAT3_ND91_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND92 (RH) */
#define RBA_REG_ERAY_NDAT3_ND92_POS                                        RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_NDAT3_ND92_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND93 (RH) */
#define RBA_REG_ERAY_NDAT3_ND93_POS                                        RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_NDAT3_ND93_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND94 (RH) */
#define RBA_REG_ERAY_NDAT3_ND94_POS                                        RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_NDAT3_ND94_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT3_ND95 (RH) */
#define RBA_REG_ERAY_NDAT3_ND95_POS                                        RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_NDAT3_ND95_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND96 (RH) */
#define RBA_REG_ERAY_NDAT4_ND96_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NDAT4_ND96_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND97 (RH) */
#define RBA_REG_ERAY_NDAT4_ND97_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_NDAT4_ND97_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND98 (RH) */
#define RBA_REG_ERAY_NDAT4_ND98_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_NDAT4_ND98_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND99 (RH) */
#define RBA_REG_ERAY_NDAT4_ND99_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_NDAT4_ND99_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND100 (RH) */
#define RBA_REG_ERAY_NDAT4_ND100_POS                                       RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_NDAT4_ND100_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND101 (RH) */
#define RBA_REG_ERAY_NDAT4_ND101_POS                                       RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_NDAT4_ND101_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND102 (RH) */
#define RBA_REG_ERAY_NDAT4_ND102_POS                                       RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_NDAT4_ND102_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND103 (RH) */
#define RBA_REG_ERAY_NDAT4_ND103_POS                                       RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_NDAT4_ND103_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND104 (RH) */
#define RBA_REG_ERAY_NDAT4_ND104_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_NDAT4_ND104_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND105 (RH) */
#define RBA_REG_ERAY_NDAT4_ND105_POS                                       RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_NDAT4_ND105_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND106 (RH) */
#define RBA_REG_ERAY_NDAT4_ND106_POS                                       RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_NDAT4_ND106_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND107 (RH) */
#define RBA_REG_ERAY_NDAT4_ND107_POS                                       RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_NDAT4_ND107_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND108 (RH) */
#define RBA_REG_ERAY_NDAT4_ND108_POS                                       RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_NDAT4_ND108_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND109 (RH) */
#define RBA_REG_ERAY_NDAT4_ND109_POS                                       RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_NDAT4_ND109_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND110 (RH) */
#define RBA_REG_ERAY_NDAT4_ND110_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_NDAT4_ND110_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND111 (RH) */
#define RBA_REG_ERAY_NDAT4_ND111_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_NDAT4_ND111_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND112 (RH) */
#define RBA_REG_ERAY_NDAT4_ND112_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_NDAT4_ND112_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND113 (RH) */
#define RBA_REG_ERAY_NDAT4_ND113_POS                                       RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_NDAT4_ND113_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND114 (RH) */
#define RBA_REG_ERAY_NDAT4_ND114_POS                                       RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_NDAT4_ND114_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND115 (RH) */
#define RBA_REG_ERAY_NDAT4_ND115_POS                                       RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_NDAT4_ND115_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND116 (RH) */
#define RBA_REG_ERAY_NDAT4_ND116_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_NDAT4_ND116_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND117 (RH) */
#define RBA_REG_ERAY_NDAT4_ND117_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_NDAT4_ND117_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND118 (RH) */
#define RBA_REG_ERAY_NDAT4_ND118_POS                                       RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_NDAT4_ND118_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND119 (RH) */
#define RBA_REG_ERAY_NDAT4_ND119_POS                                       RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_NDAT4_ND119_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND120 (RH) */
#define RBA_REG_ERAY_NDAT4_ND120_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_NDAT4_ND120_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND121 (RH) */
#define RBA_REG_ERAY_NDAT4_ND121_POS                                       RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_NDAT4_ND121_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND122 (RH) */
#define RBA_REG_ERAY_NDAT4_ND122_POS                                       RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_NDAT4_ND122_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND123 (RH) */
#define RBA_REG_ERAY_NDAT4_ND123_POS                                       RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_NDAT4_ND123_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND124 (RH) */
#define RBA_REG_ERAY_NDAT4_ND124_POS                                       RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_NDAT4_ND124_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND125 (RH) */
#define RBA_REG_ERAY_NDAT4_ND125_POS                                       RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_NDAT4_ND125_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND126 (RH) */
#define RBA_REG_ERAY_NDAT4_ND126_POS                                       RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_NDAT4_ND126_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDAT4_ND127 (RH) */
#define RBA_REG_ERAY_NDAT4_ND127_POS                                       RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_NDAT4_ND127_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC0 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC0_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MBSC1_MBC0_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC1 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC1_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MBSC1_MBC1_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC2 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC2_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MBSC1_MBC2_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC3 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC3_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MBSC1_MBC3_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC4 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC4_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MBSC1_MBC4_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC5 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC5_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MBSC1_MBC5_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC6 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC6_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MBSC1_MBC6_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC7 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC7_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MBSC1_MBC7_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC8 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC8_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MBSC1_MBC8_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC9 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC9_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MBSC1_MBC9_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC10 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC10_POS                                       RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MBSC1_MBC10_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC11 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC11_POS                                       RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MBSC1_MBC11_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC12 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC12_POS                                       RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MBSC1_MBC12_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC13 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC13_POS                                       RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_MBSC1_MBC13_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC14 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC14_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MBSC1_MBC14_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC15 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC15_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MBSC1_MBC15_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC16 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC16_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MBSC1_MBC16_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC17 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC17_POS                                       RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_MBSC1_MBC17_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC18 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC18_POS                                       RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_MBSC1_MBC18_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC19 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC19_POS                                       RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_MBSC1_MBC19_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC20 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC20_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_MBSC1_MBC20_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC21 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC21_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_MBSC1_MBC21_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC22 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC22_POS                                       RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_MBSC1_MBC22_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC23 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC23_POS                                       RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_MBSC1_MBC23_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC24 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC24_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MBSC1_MBC24_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC25 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC25_POS                                       RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MBSC1_MBC25_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC26 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC26_POS                                       RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MBSC1_MBC26_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC27 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC27_POS                                       RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MBSC1_MBC27_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC28 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC28_POS                                       RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MBSC1_MBC28_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC29 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC29_POS                                       RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MBSC1_MBC29_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC30 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC30_POS                                       RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_MBSC1_MBC30_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC1_MBC31 (RH) */
#define RBA_REG_ERAY_MBSC1_MBC31_POS                                       RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_MBSC1_MBC31_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC32 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC32_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MBSC2_MBC32_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC33 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC33_POS                                       RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MBSC2_MBC33_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC34 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC34_POS                                       RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MBSC2_MBC34_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC35 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC35_POS                                       RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MBSC2_MBC35_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC36 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC36_POS                                       RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MBSC2_MBC36_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC37 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC37_POS                                       RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MBSC2_MBC37_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC38 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC38_POS                                       RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MBSC2_MBC38_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC39 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC39_POS                                       RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MBSC2_MBC39_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC40 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC40_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MBSC2_MBC40_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC41 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC41_POS                                       RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MBSC2_MBC41_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC42 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC42_POS                                       RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MBSC2_MBC42_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC43 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC43_POS                                       RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MBSC2_MBC43_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC44 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC44_POS                                       RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MBSC2_MBC44_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC45 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC45_POS                                       RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_MBSC2_MBC45_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC46 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC46_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MBSC2_MBC46_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC47 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC47_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MBSC2_MBC47_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC48 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC48_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MBSC2_MBC48_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC49 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC49_POS                                       RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_MBSC2_MBC49_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC50 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC50_POS                                       RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_MBSC2_MBC50_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC51 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC51_POS                                       RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_MBSC2_MBC51_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC52 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC52_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_MBSC2_MBC52_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC53 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC53_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_MBSC2_MBC53_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC54 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC54_POS                                       RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_MBSC2_MBC54_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC55 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC55_POS                                       RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_MBSC2_MBC55_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC56 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC56_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MBSC2_MBC56_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC57 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC57_POS                                       RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MBSC2_MBC57_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC58 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC58_POS                                       RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MBSC2_MBC58_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC59 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC59_POS                                       RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MBSC2_MBC59_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC60 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC60_POS                                       RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MBSC2_MBC60_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC61 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC61_POS                                       RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MBSC2_MBC61_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC62 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC62_POS                                       RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_MBSC2_MBC62_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC2_MBC63 (RH) */
#define RBA_REG_ERAY_MBSC2_MBC63_POS                                       RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_MBSC2_MBC63_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC64 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC64_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MBSC3_MBC64_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC65 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC65_POS                                       RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MBSC3_MBC65_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC66 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC66_POS                                       RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MBSC3_MBC66_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC67 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC67_POS                                       RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MBSC3_MBC67_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC68 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC68_POS                                       RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MBSC3_MBC68_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC69 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC69_POS                                       RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MBSC3_MBC69_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC70 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC70_POS                                       RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MBSC3_MBC70_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC71 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC71_POS                                       RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MBSC3_MBC71_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC72 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC72_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MBSC3_MBC72_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC73 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC73_POS                                       RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MBSC3_MBC73_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC74 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC74_POS                                       RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MBSC3_MBC74_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC75 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC75_POS                                       RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MBSC3_MBC75_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC76 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC76_POS                                       RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MBSC3_MBC76_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC77 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC77_POS                                       RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_MBSC3_MBC77_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC78 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC78_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MBSC3_MBC78_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC79 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC79_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MBSC3_MBC79_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC80 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC80_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MBSC3_MBC80_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC81 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC81_POS                                       RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_MBSC3_MBC81_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC82 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC82_POS                                       RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_MBSC3_MBC82_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC83 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC83_POS                                       RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_MBSC3_MBC83_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC84 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC84_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_MBSC3_MBC84_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC85 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC85_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_MBSC3_MBC85_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC86 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC86_POS                                       RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_MBSC3_MBC86_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC87 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC87_POS                                       RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_MBSC3_MBC87_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC88 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC88_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MBSC3_MBC88_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC89 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC89_POS                                       RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MBSC3_MBC89_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC90 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC90_POS                                       RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MBSC3_MBC90_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC91 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC91_POS                                       RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MBSC3_MBC91_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC92 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC92_POS                                       RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MBSC3_MBC92_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC93 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC93_POS                                       RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MBSC3_MBC93_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC94 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC94_POS                                       RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_MBSC3_MBC94_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC3_MBC95 (RH) */
#define RBA_REG_ERAY_MBSC3_MBC95_POS                                       RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_MBSC3_MBC95_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC96 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC96_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MBSC4_MBC96_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC97 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC97_POS                                       RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MBSC4_MBC97_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC98 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC98_POS                                       RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MBSC4_MBC98_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC99 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC99_POS                                       RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MBSC4_MBC99_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC100 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC100_POS                                      RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MBSC4_MBC100_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC101 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC101_POS                                      RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MBSC4_MBC101_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC102 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC102_POS                                      RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MBSC4_MBC102_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC103 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC103_POS                                      RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MBSC4_MBC103_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC104 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC104_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MBSC4_MBC104_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC105 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC105_POS                                      RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MBSC4_MBC105_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC106 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC106_POS                                      RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MBSC4_MBC106_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC107 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC107_POS                                      RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MBSC4_MBC107_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC108 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC108_POS                                      RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MBSC4_MBC108_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC109 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC109_POS                                      RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_MBSC4_MBC109_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC110 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC110_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MBSC4_MBC110_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC111 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC111_POS                                      RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MBSC4_MBC111_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC112 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC112_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MBSC4_MBC112_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC113 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC113_POS                                      RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_MBSC4_MBC113_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC114 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC114_POS                                      RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_MBSC4_MBC114_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC115 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC115_POS                                      RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_MBSC4_MBC115_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC116 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC116_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_MBSC4_MBC116_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC117 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC117_POS                                      RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_MBSC4_MBC117_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC118 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC118_POS                                      RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_MBSC4_MBC118_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC119 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC119_POS                                      RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_MBSC4_MBC119_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC120 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC120_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MBSC4_MBC120_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC121 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC121_POS                                      RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MBSC4_MBC121_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC122 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC122_POS                                      RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MBSC4_MBC122_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC123 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC123_POS                                      RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MBSC4_MBC123_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC124 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC124_POS                                      RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MBSC4_MBC124_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC125 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC125_POS                                      RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MBSC4_MBC125_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC126 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC126_POS                                      RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_MBSC4_MBC126_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBSC4_MBC127 (RH) */
#define RBA_REG_ERAY_MBSC4_MBC127_POS                                      RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_MBSC4_MBC127_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP0 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP0_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NDIC1_NDIP0_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP1 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP1_POS                                       RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_NDIC1_NDIP1_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP2 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP2_POS                                       RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_NDIC1_NDIP2_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP3 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP3_POS                                       RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_NDIC1_NDIP3_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP4 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP4_POS                                       RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_NDIC1_NDIP4_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP5 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP5_POS                                       RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_NDIC1_NDIP5_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP6 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP6_POS                                       RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_NDIC1_NDIP6_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP7 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP7_POS                                       RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_NDIC1_NDIP7_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP8 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP8_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_NDIC1_NDIP8_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP9 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP9_POS                                       RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_NDIC1_NDIP9_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP10 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP10_POS                                      RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_NDIC1_NDIP10_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP11 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP11_POS                                      RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_NDIC1_NDIP11_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP12 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP12_POS                                      RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_NDIC1_NDIP12_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP13 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP13_POS                                      RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_NDIC1_NDIP13_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP14 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP14_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_NDIC1_NDIP14_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP15 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP15_POS                                      RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_NDIC1_NDIP15_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP16 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP16_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_NDIC1_NDIP16_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP17 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP17_POS                                      RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_NDIC1_NDIP17_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP18 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP18_POS                                      RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_NDIC1_NDIP18_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP19 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP19_POS                                      RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_NDIC1_NDIP19_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP20 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP20_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_NDIC1_NDIP20_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP21 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP21_POS                                      RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_NDIC1_NDIP21_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP22 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP22_POS                                      RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_NDIC1_NDIP22_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP23 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP23_POS                                      RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_NDIC1_NDIP23_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP24 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP24_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_NDIC1_NDIP24_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP25 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP25_POS                                      RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_NDIC1_NDIP25_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP26 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP26_POS                                      RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_NDIC1_NDIP26_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP27 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP27_POS                                      RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_NDIC1_NDIP27_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP28 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP28_POS                                      RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_NDIC1_NDIP28_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP29 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP29_POS                                      RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_NDIC1_NDIP29_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP30 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP30_POS                                      RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_NDIC1_NDIP30_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC1_NDIP31 (RW) */
#define RBA_REG_ERAY_NDIC1_NDIP31_POS                                      RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_NDIC1_NDIP31_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP32 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP32_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NDIC2_NDIP32_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP33 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP33_POS                                      RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_NDIC2_NDIP33_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP34 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP34_POS                                      RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_NDIC2_NDIP34_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP35 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP35_POS                                      RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_NDIC2_NDIP35_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP36 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP36_POS                                      RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_NDIC2_NDIP36_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP37 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP37_POS                                      RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_NDIC2_NDIP37_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP38 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP38_POS                                      RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_NDIC2_NDIP38_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP39 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP39_POS                                      RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_NDIC2_NDIP39_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP40 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP40_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_NDIC2_NDIP40_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP41 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP41_POS                                      RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_NDIC2_NDIP41_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP42 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP42_POS                                      RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_NDIC2_NDIP42_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP43 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP43_POS                                      RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_NDIC2_NDIP43_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP44 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP44_POS                                      RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_NDIC2_NDIP44_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP45 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP45_POS                                      RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_NDIC2_NDIP45_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP46 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP46_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_NDIC2_NDIP46_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP47 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP47_POS                                      RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_NDIC2_NDIP47_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP48 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP48_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_NDIC2_NDIP48_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP49 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP49_POS                                      RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_NDIC2_NDIP49_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP50 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP50_POS                                      RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_NDIC2_NDIP50_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP51 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP51_POS                                      RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_NDIC2_NDIP51_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP52 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP52_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_NDIC2_NDIP52_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP53 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP53_POS                                      RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_NDIC2_NDIP53_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP54 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP54_POS                                      RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_NDIC2_NDIP54_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP55 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP55_POS                                      RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_NDIC2_NDIP55_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP56 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP56_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_NDIC2_NDIP56_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP57 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP57_POS                                      RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_NDIC2_NDIP57_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP58 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP58_POS                                      RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_NDIC2_NDIP58_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP59 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP59_POS                                      RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_NDIC2_NDIP59_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP60 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP60_POS                                      RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_NDIC2_NDIP60_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP61 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP61_POS                                      RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_NDIC2_NDIP61_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP62 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP62_POS                                      RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_NDIC2_NDIP62_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC2_NDIP63 (RW) */
#define RBA_REG_ERAY_NDIC2_NDIP63_POS                                      RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_NDIC2_NDIP63_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP64 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP64_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NDIC3_NDIP64_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP65 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP65_POS                                      RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_NDIC3_NDIP65_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP66 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP66_POS                                      RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_NDIC3_NDIP66_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP67 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP67_POS                                      RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_NDIC3_NDIP67_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP68 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP68_POS                                      RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_NDIC3_NDIP68_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP69 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP69_POS                                      RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_NDIC3_NDIP69_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP70 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP70_POS                                      RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_NDIC3_NDIP70_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP71 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP71_POS                                      RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_NDIC3_NDIP71_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP72 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP72_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_NDIC3_NDIP72_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP73 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP73_POS                                      RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_NDIC3_NDIP73_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP74 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP74_POS                                      RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_NDIC3_NDIP74_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP75 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP75_POS                                      RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_NDIC3_NDIP75_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP76 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP76_POS                                      RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_NDIC3_NDIP76_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP77 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP77_POS                                      RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_NDIC3_NDIP77_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP78 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP78_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_NDIC3_NDIP78_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP79 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP79_POS                                      RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_NDIC3_NDIP79_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP80 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP80_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_NDIC3_NDIP80_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP81 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP81_POS                                      RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_NDIC3_NDIP81_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP82 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP82_POS                                      RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_NDIC3_NDIP82_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP83 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP83_POS                                      RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_NDIC3_NDIP83_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP84 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP84_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_NDIC3_NDIP84_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP85 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP85_POS                                      RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_NDIC3_NDIP85_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP86 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP86_POS                                      RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_NDIC3_NDIP86_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP87 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP87_POS                                      RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_NDIC3_NDIP87_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP88 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP88_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_NDIC3_NDIP88_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP89 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP89_POS                                      RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_NDIC3_NDIP89_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP90 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP90_POS                                      RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_NDIC3_NDIP90_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP91 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP91_POS                                      RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_NDIC3_NDIP91_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP92 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP92_POS                                      RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_NDIC3_NDIP92_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP93 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP93_POS                                      RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_NDIC3_NDIP93_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP94 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP94_POS                                      RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_NDIC3_NDIP94_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC3_NDIP95 (RW) */
#define RBA_REG_ERAY_NDIC3_NDIP95_POS                                      RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_NDIC3_NDIP95_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP96 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP96_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NDIC4_NDIP96_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP97 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP97_POS                                      RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_NDIC4_NDIP97_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP98 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP98_POS                                      RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_NDIC4_NDIP98_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP99 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP99_POS                                      RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_NDIC4_NDIP99_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP100 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP100_POS                                     RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_NDIC4_NDIP100_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP101 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP101_POS                                     RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_NDIC4_NDIP101_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP102 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP102_POS                                     RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_NDIC4_NDIP102_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP103 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP103_POS                                     RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_NDIC4_NDIP103_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP104 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP104_POS                                     RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_NDIC4_NDIP104_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP105 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP105_POS                                     RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_NDIC4_NDIP105_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP106 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP106_POS                                     RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_NDIC4_NDIP106_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP107 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP107_POS                                     RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_NDIC4_NDIP107_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP108 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP108_POS                                     RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_NDIC4_NDIP108_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP109 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP109_POS                                     RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_NDIC4_NDIP109_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP110 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP110_POS                                     RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_NDIC4_NDIP110_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP111 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP111_POS                                     RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_NDIC4_NDIP111_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP112 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP112_POS                                     RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_NDIC4_NDIP112_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP113 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP113_POS                                     RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_NDIC4_NDIP113_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP114 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP114_POS                                     RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_NDIC4_NDIP114_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP115 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP115_POS                                     RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_NDIC4_NDIP115_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP116 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP116_POS                                     RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_NDIC4_NDIP116_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP117 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP117_POS                                     RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_NDIC4_NDIP117_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP118 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP118_POS                                     RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_NDIC4_NDIP118_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP119 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP119_POS                                     RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_NDIC4_NDIP119_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP120 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP120_POS                                     RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_NDIC4_NDIP120_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP121 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP121_POS                                     RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_NDIC4_NDIP121_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP122 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP122_POS                                     RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_NDIC4_NDIP122_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP123 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP123_POS                                     RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_NDIC4_NDIP123_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP124 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP124_POS                                     RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_NDIC4_NDIP124_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP125 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP125_POS                                     RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_NDIC4_NDIP125_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP126 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP126_POS                                     RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_NDIC4_NDIP126_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NDIC4_NDIP127 (RW) */
#define RBA_REG_ERAY_NDIC4_NDIP127_POS                                     RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_NDIC4_NDIP127_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP0 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP0_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MSIC1_MSIP0_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP1 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP1_POS                                       RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MSIC1_MSIP1_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP2 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP2_POS                                       RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MSIC1_MSIP2_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP3 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP3_POS                                       RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MSIC1_MSIP3_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP4 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP4_POS                                       RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MSIC1_MSIP4_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP5 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP5_POS                                       RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MSIC1_MSIP5_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP6 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP6_POS                                       RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MSIC1_MSIP6_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP7 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP7_POS                                       RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MSIC1_MSIP7_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP8 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP8_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MSIC1_MSIP8_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP9 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP9_POS                                       RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MSIC1_MSIP9_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP10 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP10_POS                                      RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MSIC1_MSIP10_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP11 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP11_POS                                      RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MSIC1_MSIP11_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP12 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP12_POS                                      RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MSIC1_MSIP12_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP13 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP13_POS                                      RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_MSIC1_MSIP13_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP14 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP14_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MSIC1_MSIP14_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP15 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP15_POS                                      RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MSIC1_MSIP15_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP16 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP16_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MSIC1_MSIP16_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP17 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP17_POS                                      RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_MSIC1_MSIP17_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP18 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP18_POS                                      RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_MSIC1_MSIP18_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP19 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP19_POS                                      RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_MSIC1_MSIP19_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP20 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP20_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_MSIC1_MSIP20_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP21 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP21_POS                                      RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_MSIC1_MSIP21_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP22 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP22_POS                                      RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_MSIC1_MSIP22_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP23 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP23_POS                                      RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_MSIC1_MSIP23_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP24 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP24_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MSIC1_MSIP24_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP25 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP25_POS                                      RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MSIC1_MSIP25_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP26 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP26_POS                                      RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MSIC1_MSIP26_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP27 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP27_POS                                      RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MSIC1_MSIP27_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP28 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP28_POS                                      RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MSIC1_MSIP28_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP29 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP29_POS                                      RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MSIC1_MSIP29_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP30 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP30_POS                                      RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_MSIC1_MSIP30_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC1_MSIP31 (RW) */
#define RBA_REG_ERAY_MSIC1_MSIP31_POS                                      RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_MSIC1_MSIP31_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP32 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP32_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MSIC2_MSIP32_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP33 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP33_POS                                      RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MSIC2_MSIP33_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP34 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP34_POS                                      RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MSIC2_MSIP34_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP35 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP35_POS                                      RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MSIC2_MSIP35_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP36 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP36_POS                                      RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MSIC2_MSIP36_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP37 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP37_POS                                      RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MSIC2_MSIP37_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP38 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP38_POS                                      RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MSIC2_MSIP38_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP39 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP39_POS                                      RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MSIC2_MSIP39_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP40 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP40_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MSIC2_MSIP40_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP41 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP41_POS                                      RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MSIC2_MSIP41_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP42 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP42_POS                                      RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MSIC2_MSIP42_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP43 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP43_POS                                      RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MSIC2_MSIP43_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP44 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP44_POS                                      RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MSIC2_MSIP44_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP45 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP45_POS                                      RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_MSIC2_MSIP45_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP46 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP46_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MSIC2_MSIP46_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP47 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP47_POS                                      RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MSIC2_MSIP47_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP48 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP48_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MSIC2_MSIP48_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP49 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP49_POS                                      RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_MSIC2_MSIP49_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP50 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP50_POS                                      RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_MSIC2_MSIP50_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP51 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP51_POS                                      RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_MSIC2_MSIP51_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP52 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP52_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_MSIC2_MSIP52_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP53 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP53_POS                                      RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_MSIC2_MSIP53_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP54 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP54_POS                                      RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_MSIC2_MSIP54_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP55 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP55_POS                                      RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_MSIC2_MSIP55_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP56 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP56_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MSIC2_MSIP56_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP57 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP57_POS                                      RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MSIC2_MSIP57_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP58 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP58_POS                                      RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MSIC2_MSIP58_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP59 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP59_POS                                      RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MSIC2_MSIP59_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP60 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP60_POS                                      RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MSIC2_MSIP60_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP61 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP61_POS                                      RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MSIC2_MSIP61_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP62 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP62_POS                                      RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_MSIC2_MSIP62_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC2_MSIP63 (RH) */
#define RBA_REG_ERAY_MSIC2_MSIP63_POS                                      RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_MSIC2_MSIP63_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP64 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP64_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MSIC3_MSIP64_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP65 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP65_POS                                      RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MSIC3_MSIP65_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP66 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP66_POS                                      RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MSIC3_MSIP66_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP67 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP67_POS                                      RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MSIC3_MSIP67_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP68 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP68_POS                                      RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MSIC3_MSIP68_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP69 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP69_POS                                      RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MSIC3_MSIP69_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP70 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP70_POS                                      RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MSIC3_MSIP70_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP71 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP71_POS                                      RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MSIC3_MSIP71_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP72 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP72_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MSIC3_MSIP72_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP73 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP73_POS                                      RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MSIC3_MSIP73_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP74 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP74_POS                                      RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MSIC3_MSIP74_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP75 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP75_POS                                      RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MSIC3_MSIP75_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP76 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP76_POS                                      RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MSIC3_MSIP76_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP77 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP77_POS                                      RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_MSIC3_MSIP77_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP78 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP78_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MSIC3_MSIP78_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP79 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP79_POS                                      RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MSIC3_MSIP79_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP80 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP80_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MSIC3_MSIP80_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP81 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP81_POS                                      RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_MSIC3_MSIP81_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP82 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP82_POS                                      RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_MSIC3_MSIP82_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP83 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP83_POS                                      RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_MSIC3_MSIP83_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP84 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP84_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_MSIC3_MSIP84_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP85 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP85_POS                                      RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_MSIC3_MSIP85_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP86 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP86_POS                                      RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_MSIC3_MSIP86_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP87 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP87_POS                                      RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_MSIC3_MSIP87_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP88 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP88_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MSIC3_MSIP88_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP89 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP89_POS                                      RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MSIC3_MSIP89_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP90 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP90_POS                                      RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MSIC3_MSIP90_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP91 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP91_POS                                      RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MSIC3_MSIP91_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP92 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP92_POS                                      RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MSIC3_MSIP92_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP93 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP93_POS                                      RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MSIC3_MSIP93_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP94 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP94_POS                                      RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_MSIC3_MSIP94_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC3_MSIP95 (RW) */
#define RBA_REG_ERAY_MSIC3_MSIP95_POS                                      RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_MSIC3_MSIP95_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP96 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP96_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MSIC4_MSIP96_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP97 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP97_POS                                      RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MSIC4_MSIP97_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP98 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP98_POS                                      RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MSIC4_MSIP98_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP99 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP99_POS                                      RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MSIC4_MSIP99_LEN                                      RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP100 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP100_POS                                     RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MSIC4_MSIP100_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP101 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP101_POS                                     RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MSIC4_MSIP101_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP102 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP102_POS                                     RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MSIC4_MSIP102_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP103 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP103_POS                                     RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MSIC4_MSIP103_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP104 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP104_POS                                     RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MSIC4_MSIP104_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP105 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP105_POS                                     RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MSIC4_MSIP105_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP106 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP106_POS                                     RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MSIC4_MSIP106_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP107 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP107_POS                                     RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MSIC4_MSIP107_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP108 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP108_POS                                     RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MSIC4_MSIP108_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP109 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP109_POS                                     RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_MSIC4_MSIP109_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP110 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP110_POS                                     RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MSIC4_MSIP110_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP111 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP111_POS                                     RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MSIC4_MSIP111_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP112 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP112_POS                                     RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MSIC4_MSIP112_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP113 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP113_POS                                     RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_MSIC4_MSIP113_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP114 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP114_POS                                     RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_MSIC4_MSIP114_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP115 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP115_POS                                     RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_MSIC4_MSIP115_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP116 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP116_POS                                     RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_MSIC4_MSIP116_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP117 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP117_POS                                     RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_MSIC4_MSIP117_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP118 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP118_POS                                     RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_MSIC4_MSIP118_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP119 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP119_POS                                     RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_MSIC4_MSIP119_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP120 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP120_POS                                     RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MSIC4_MSIP120_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP121 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP121_POS                                     RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MSIC4_MSIP121_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP122 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP122_POS                                     RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MSIC4_MSIP122_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP123 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP123_POS                                     RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MSIC4_MSIP123_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP124 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP124_POS                                     RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MSIC4_MSIP124_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP125 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP125_POS                                     RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MSIC4_MSIP125_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP126 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP126_POS                                     RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_MSIC4_MSIP126_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MSIC4_MSIP127 (RW) */
#define RBA_REG_ERAY_MSIC4_MSIP127_POS                                     RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_MSIC4_MSIP127_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CREL_DAY (R) */
#define RBA_REG_ERAY_CREL_DAY_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CREL_DAY_LEN                                          RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_CREL_MON (R) */
#define RBA_REG_ERAY_CREL_MON_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_CREL_MON_LEN                                          RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_CREL_YEAR (R) */
#define RBA_REG_ERAY_CREL_YEAR_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_CREL_YEAR_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_CREL_SUBSTEP (R) */
#define RBA_REG_ERAY_CREL_SUBSTEP_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_CREL_SUBSTEP_LEN                                      RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_CREL_STEP (R) */
#define RBA_REG_ERAY_CREL_STEP_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_CREL_STEP_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_CREL_REL (R) */
#define RBA_REG_ERAY_CREL_REL_POS                                          RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_CREL_REL_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_ENDN_ETV (R) */
#define RBA_REG_ERAY_ENDN_ETV_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ENDN_ETV_LEN                                          RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_WRDS01_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS01_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS01_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS01_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS01_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS01_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS01_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS01_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS01_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS01_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS01_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS01_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS02_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS02_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS02_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS02_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS02_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS02_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS02_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS02_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS02_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS02_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS02_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS02_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS03_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS03_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS03_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS03_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS03_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS03_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS03_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS03_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS03_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS03_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS03_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS03_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS04_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS04_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS04_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS04_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS04_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS04_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS04_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS04_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS04_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS04_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS04_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS04_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS05_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS05_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS05_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS05_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS05_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS05_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS05_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS05_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS05_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS05_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS05_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS05_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS06_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS06_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS06_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS06_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS06_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS06_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS06_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS06_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS06_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS06_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS06_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS06_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS07_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS07_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS07_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS07_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS07_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS07_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS07_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS07_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS07_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS07_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS07_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS07_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS08_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS08_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS08_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS08_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS08_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS08_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS08_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS08_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS08_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS08_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS08_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS08_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS09_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS09_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS09_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS09_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS09_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS09_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS09_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS09_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS09_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS09_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS09_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS09_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS10_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS10_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS10_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS10_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS10_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS10_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS10_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS10_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS10_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS10_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS10_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS10_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS11_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS11_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS11_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS11_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS11_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS11_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS11_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS11_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS11_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS11_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS11_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS11_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS12_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS12_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS12_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS12_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS12_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS12_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS12_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS12_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS12_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS12_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS12_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS12_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS13_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS13_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS13_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS13_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS13_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS13_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS13_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS13_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS13_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS13_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS13_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS13_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS14_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS14_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS14_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS14_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS14_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS14_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS14_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS14_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS14_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS14_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS14_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS14_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS15_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS15_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS15_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS15_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS15_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS15_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS15_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS15_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS15_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS15_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS15_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS15_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS16_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS16_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS16_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS16_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS16_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS16_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS16_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS16_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS16_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS16_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS16_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS16_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS17_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS17_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS17_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS17_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS17_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS17_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS17_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS17_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS17_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS17_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS17_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS17_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS18_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS18_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS18_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS18_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS18_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS18_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS18_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS18_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS18_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS18_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS18_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS18_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS19_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS19_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS19_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS19_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS19_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS19_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS19_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS19_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS19_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS19_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS19_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS19_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS20_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS20_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS20_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS20_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS20_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS20_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS20_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS20_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS20_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS20_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS20_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS20_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS21_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS21_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS21_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS21_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS21_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS21_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS21_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS21_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS21_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS21_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS21_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS21_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS22_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS22_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS22_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS22_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS22_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS22_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS22_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS22_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS22_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS22_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS22_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS22_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS23_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS23_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS23_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS23_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS23_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS23_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS23_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS23_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS23_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS23_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS23_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS23_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS24_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS24_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS24_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS24_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS24_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS24_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS24_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS24_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS24_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS24_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS24_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS24_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS25_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS25_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS25_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS25_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS25_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS25_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS25_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS25_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS25_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS25_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS25_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS25_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS26_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS26_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS26_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS26_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS26_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS26_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS26_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS26_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS26_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS26_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS26_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS26_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS27_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS27_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS27_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS27_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS27_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS27_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS27_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS27_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS27_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS27_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS27_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS27_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS28_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS28_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS28_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS28_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS28_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS28_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS28_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS28_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS28_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS28_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS28_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS28_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS29_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS29_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS29_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS29_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS29_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS29_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS29_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS29_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS29_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS29_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS29_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS29_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS30_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS30_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS30_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS30_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS30_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS30_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS30_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS30_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS30_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS30_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS30_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS30_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS31_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS31_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS31_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS31_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS31_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS31_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS31_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS31_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS31_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS31_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS31_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS31_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS32_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS32_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS32_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS32_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS32_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS32_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS32_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS32_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS32_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS32_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS32_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS32_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS33_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS33_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS33_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS33_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS33_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS33_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS33_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS33_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS33_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS33_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS33_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS33_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS34_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS34_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS34_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS34_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS34_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS34_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS34_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS34_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS34_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS34_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS34_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS34_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS35_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS35_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS35_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS35_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS35_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS35_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS35_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS35_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS35_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS35_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS35_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS35_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS36_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS36_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS36_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS36_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS36_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS36_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS36_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS36_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS36_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS36_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS36_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS36_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS37_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS37_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS37_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS37_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS37_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS37_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS37_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS37_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS37_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS37_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS37_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS37_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS38_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS38_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS38_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS38_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS38_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS38_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS38_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS38_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS38_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS38_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS38_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS38_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS39_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS39_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS39_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS39_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS39_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS39_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS39_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS39_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS39_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS39_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS39_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS39_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS40_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS40_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS40_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS40_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS40_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS40_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS40_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS40_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS40_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS40_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS40_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS40_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS41_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS41_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS41_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS41_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS41_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS41_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS41_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS41_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS41_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS41_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS41_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS41_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS42_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS42_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS42_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS42_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS42_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS42_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS42_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS42_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS42_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS42_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS42_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS42_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS43_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS43_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS43_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS43_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS43_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS43_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS43_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS43_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS43_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS43_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS43_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS43_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS44_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS44_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS44_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS44_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS44_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS44_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS44_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS44_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS44_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS44_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS44_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS44_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS45_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS45_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS45_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS45_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS45_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS45_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS45_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS45_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS45_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS45_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS45_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS45_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS46_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS46_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS46_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS46_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS46_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS46_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS46_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS46_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS46_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS46_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS46_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS46_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS47_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS47_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS47_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS47_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS47_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS47_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS47_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS47_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS47_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS47_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS47_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS47_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS48_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS48_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS48_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS48_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS48_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS48_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS48_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS48_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS48_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS48_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS48_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS48_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS49_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS49_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS49_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS49_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS49_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS49_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS49_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS49_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS49_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS49_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS49_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS49_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS50_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS50_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS50_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS50_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS50_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS50_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS50_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS50_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS50_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS50_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS50_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS50_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS51_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS51_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS51_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS51_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS51_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS51_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS51_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS51_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS51_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS51_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS51_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS51_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS52_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS52_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS52_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS52_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS52_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS52_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS52_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS52_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS52_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS52_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS52_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS52_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS53_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS53_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS53_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS53_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS53_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS53_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS53_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS53_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS53_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS53_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS53_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS53_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS54_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS54_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS54_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS54_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS54_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS54_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS54_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS54_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS54_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS54_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS54_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS54_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS55_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS55_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS55_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS55_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS55_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS55_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS55_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS55_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS55_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS55_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS55_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS55_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS56_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS56_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS56_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS56_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS56_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS56_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS56_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS56_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS56_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS56_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS56_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS56_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS57_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS57_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS57_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS57_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS57_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS57_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS57_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS57_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS57_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS57_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS57_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS57_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS58_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS58_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS58_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS58_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS58_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS58_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS58_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS58_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS58_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS58_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS58_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS58_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS59_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS59_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS59_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS59_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS59_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS59_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS59_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS59_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS59_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS59_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS59_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS59_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS60_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS60_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS60_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS60_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS60_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS60_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS60_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS60_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS60_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS60_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS60_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS60_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS61_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS61_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS61_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS61_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS61_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS61_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS61_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS61_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS61_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS61_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS61_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS61_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS62_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS62_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS62_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS62_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS62_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS62_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS62_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS62_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS62_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS62_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS62_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS62_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS63_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS63_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS63_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS63_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS63_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS63_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS63_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS63_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS63_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS63_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS63_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS63_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS64_MDWB0 (RW) */
#define RBA_REG_ERAY_WRDS64_MDWB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRDS64_MDWB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS64_MDWB1 (RW) */
#define RBA_REG_ERAY_WRDS64_MDWB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_WRDS64_MDWB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS64_MDWB2 (RW) */
#define RBA_REG_ERAY_WRDS64_MDWB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRDS64_MDWB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRDS64_MDWB3 (RW) */
#define RBA_REG_ERAY_WRDS64_MDWB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRDS64_MDWB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_WRHS1_FID (RW) */
#define RBA_REG_ERAY_WRHS1_FID_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRHS1_FID_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_WRHS1_CYC (RW) */
#define RBA_REG_ERAY_WRHS1_CYC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRHS1_CYC_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_WRHS1_CHA (RW) */
#define RBA_REG_ERAY_WRHS1_CHA_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRHS1_CHA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_CHB (RW) */
#define RBA_REG_ERAY_WRHS1_CHB_POS                                         RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_WRHS1_CHB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_CFG (RW) */
#define RBA_REG_ERAY_WRHS1_CFG_POS                                         RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_WRHS1_CFG_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_PPIT (RW) */
#define RBA_REG_ERAY_WRHS1_PPIT_POS                                        RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_WRHS1_PPIT_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_TXM (RW) */
#define RBA_REG_ERAY_WRHS1_TXM_POS                                         RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_WRHS1_TXM_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_MBI (RW) */
#define RBA_REG_ERAY_WRHS1_MBI_POS                                         RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_WRHS1_MBI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS2_CRC (RW) */
#define RBA_REG_ERAY_WRHS2_CRC_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRHS2_CRC_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_WRHS2_PLC (RW) */
#define RBA_REG_ERAY_WRHS2_PLC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRHS2_PLC_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_WRHS3_DP (RW) */
#define RBA_REG_ERAY_WRHS3_DP_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRHS3_DP_LEN                                          RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_IBCM_LHSH (RWH) */
#define RBA_REG_ERAY_IBCM_LHSH_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_IBCM_LHSH_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_LDSH (RWH) */
#define RBA_REG_ERAY_IBCM_LDSH_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_IBCM_LDSH_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_STXRH (RWH) */
#define RBA_REG_ERAY_IBCM_STXRH_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_IBCM_STXRH_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_LHSS (RH) */
#define RBA_REG_ERAY_IBCM_LHSS_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_IBCM_LHSS_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_LDSS (RH) */
#define RBA_REG_ERAY_IBCM_LDSS_POS                                         RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_IBCM_LDSS_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_STXRS (RH) */
#define RBA_REG_ERAY_IBCM_STXRS_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_IBCM_STXRS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCR_IBRH (RWH) */
#define RBA_REG_ERAY_IBCR_IBRH_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_IBCR_IBRH_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_IBCR_IBSYH (RH) */
#define RBA_REG_ERAY_IBCR_IBSYH_POS                                        RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_IBCR_IBSYH_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCR_IBRS (RH) */
#define RBA_REG_ERAY_IBCR_IBRS_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_IBCR_IBRS_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_IBCR_IBSYS (RH) */
#define RBA_REG_ERAY_IBCR_IBSYS_POS                                        RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_IBCR_IBSYS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDDS01_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS01_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS01_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS01_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS01_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS01_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS01_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS01_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS01_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS01_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS01_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS01_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS02_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS02_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS02_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS02_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS02_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS02_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS02_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS02_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS02_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS02_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS02_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS02_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS03_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS03_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS03_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS03_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS03_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS03_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS03_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS03_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS03_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS03_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS03_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS03_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS04_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS04_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS04_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS04_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS04_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS04_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS04_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS04_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS04_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS04_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS04_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS04_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS05_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS05_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS05_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS05_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS05_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS05_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS05_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS05_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS05_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS05_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS05_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS05_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS06_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS06_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS06_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS06_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS06_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS06_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS06_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS06_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS06_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS06_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS06_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS06_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS07_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS07_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS07_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS07_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS07_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS07_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS07_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS07_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS07_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS07_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS07_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS07_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS08_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS08_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS08_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS08_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS08_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS08_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS08_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS08_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS08_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS08_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS08_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS08_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS09_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS09_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS09_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS09_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS09_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS09_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS09_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS09_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS09_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS09_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS09_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS09_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS10_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS10_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS10_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS10_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS10_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS10_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS10_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS10_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS10_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS10_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS10_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS10_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS11_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS11_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS11_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS11_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS11_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS11_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS11_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS11_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS11_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS11_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS11_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS11_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS12_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS12_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS12_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS12_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS12_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS12_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS12_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS12_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS12_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS12_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS12_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS12_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS13_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS13_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS13_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS13_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS13_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS13_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS13_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS13_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS13_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS13_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS13_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS13_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS14_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS14_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS14_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS14_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS14_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS14_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS14_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS14_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS14_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS14_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS14_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS14_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS15_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS15_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS15_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS15_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS15_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS15_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS15_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS15_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS15_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS15_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS15_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS15_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS16_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS16_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS16_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS16_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS16_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS16_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS16_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS16_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS16_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS16_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS16_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS16_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS17_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS17_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS17_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS17_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS17_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS17_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS17_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS17_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS17_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS17_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS17_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS17_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS18_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS18_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS18_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS18_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS18_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS18_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS18_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS18_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS18_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS18_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS18_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS18_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS19_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS19_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS19_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS19_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS19_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS19_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS19_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS19_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS19_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS19_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS19_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS19_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS20_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS20_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS20_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS20_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS20_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS20_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS20_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS20_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS20_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS20_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS20_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS20_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS21_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS21_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS21_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS21_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS21_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS21_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS21_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS21_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS21_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS21_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS21_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS21_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS22_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS22_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS22_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS22_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS22_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS22_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS22_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS22_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS22_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS22_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS22_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS22_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS23_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS23_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS23_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS23_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS23_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS23_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS23_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS23_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS23_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS23_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS23_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS23_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS24_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS24_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS24_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS24_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS24_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS24_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS24_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS24_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS24_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS24_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS24_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS24_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS25_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS25_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS25_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS25_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS25_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS25_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS25_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS25_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS25_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS25_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS25_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS25_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS26_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS26_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS26_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS26_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS26_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS26_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS26_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS26_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS26_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS26_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS26_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS26_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS27_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS27_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS27_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS27_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS27_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS27_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS27_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS27_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS27_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS27_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS27_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS27_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS28_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS28_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS28_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS28_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS28_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS28_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS28_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS28_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS28_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS28_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS28_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS28_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS29_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS29_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS29_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS29_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS29_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS29_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS29_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS29_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS29_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS29_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS29_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS29_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS30_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS30_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS30_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS30_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS30_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS30_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS30_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS30_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS30_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS30_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS30_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS30_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS31_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS31_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS31_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS31_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS31_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS31_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS31_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS31_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS31_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS31_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS31_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS31_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS32_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS32_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS32_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS32_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS32_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS32_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS32_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS32_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS32_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS32_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS32_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS32_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS33_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS33_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS33_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS33_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS33_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS33_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS33_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS33_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS33_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS33_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS33_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS33_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS34_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS34_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS34_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS34_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS34_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS34_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS34_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS34_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS34_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS34_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS34_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS34_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS35_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS35_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS35_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS35_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS35_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS35_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS35_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS35_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS35_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS35_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS35_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS35_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS36_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS36_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS36_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS36_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS36_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS36_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS36_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS36_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS36_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS36_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS36_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS36_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS37_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS37_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS37_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS37_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS37_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS37_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS37_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS37_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS37_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS37_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS37_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS37_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS38_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS38_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS38_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS38_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS38_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS38_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS38_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS38_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS38_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS38_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS38_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS38_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS39_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS39_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS39_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS39_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS39_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS39_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS39_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS39_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS39_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS39_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS39_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS39_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS40_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS40_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS40_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS40_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS40_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS40_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS40_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS40_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS40_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS40_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS40_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS40_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS41_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS41_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS41_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS41_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS41_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS41_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS41_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS41_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS41_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS41_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS41_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS41_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS42_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS42_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS42_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS42_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS42_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS42_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS42_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS42_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS42_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS42_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS42_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS42_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS43_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS43_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS43_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS43_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS43_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS43_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS43_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS43_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS43_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS43_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS43_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS43_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS44_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS44_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS44_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS44_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS44_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS44_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS44_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS44_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS44_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS44_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS44_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS44_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS45_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS45_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS45_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS45_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS45_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS45_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS45_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS45_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS45_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS45_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS45_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS45_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS46_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS46_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS46_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS46_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS46_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS46_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS46_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS46_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS46_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS46_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS46_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS46_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS47_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS47_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS47_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS47_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS47_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS47_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS47_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS47_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS47_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS47_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS47_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS47_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS48_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS48_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS48_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS48_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS48_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS48_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS48_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS48_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS48_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS48_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS48_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS48_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS49_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS49_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS49_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS49_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS49_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS49_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS49_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS49_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS49_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS49_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS49_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS49_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS50_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS50_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS50_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS50_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS50_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS50_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS50_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS50_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS50_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS50_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS50_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS50_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS51_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS51_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS51_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS51_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS51_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS51_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS51_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS51_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS51_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS51_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS51_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS51_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS52_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS52_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS52_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS52_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS52_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS52_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS52_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS52_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS52_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS52_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS52_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS52_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS53_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS53_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS53_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS53_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS53_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS53_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS53_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS53_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS53_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS53_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS53_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS53_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS54_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS54_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS54_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS54_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS54_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS54_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS54_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS54_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS54_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS54_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS54_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS54_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS55_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS55_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS55_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS55_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS55_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS55_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS55_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS55_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS55_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS55_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS55_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS55_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS56_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS56_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS56_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS56_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS56_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS56_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS56_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS56_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS56_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS56_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS56_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS56_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS57_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS57_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS57_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS57_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS57_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS57_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS57_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS57_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS57_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS57_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS57_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS57_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS58_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS58_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS58_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS58_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS58_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS58_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS58_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS58_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS58_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS58_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS58_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS58_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS59_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS59_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS59_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS59_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS59_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS59_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS59_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS59_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS59_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS59_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS59_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS59_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS60_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS60_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS60_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS60_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS60_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS60_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS60_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS60_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS60_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS60_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS60_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS60_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS61_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS61_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS61_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS61_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS61_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS61_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS61_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS61_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS61_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS61_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS61_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS61_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS62_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS62_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS62_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS62_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS62_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS62_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS62_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS62_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS62_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS62_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS62_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS62_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS63_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS63_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS63_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS63_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS63_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS63_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS63_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS63_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS63_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS63_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS63_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS63_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS64_MDRB0 (RH) */
#define RBA_REG_ERAY_RDDS64_MDRB0_POS                                      RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDDS64_MDRB0_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS64_MDRB1 (RH) */
#define RBA_REG_ERAY_RDDS64_MDRB1_POS                                      RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_RDDS64_MDRB1_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS64_MDRB2 (RH) */
#define RBA_REG_ERAY_RDDS64_MDRB2_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDDS64_MDRB2_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDDS64_MDRB3 (RH) */
#define RBA_REG_ERAY_RDDS64_MDRB3_POS                                      RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDDS64_MDRB3_LEN                                      RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_RDHS1_FID (RH) */
#define RBA_REG_ERAY_RDHS1_FID_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDHS1_FID_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_RDHS1_CYC (RH) */
#define RBA_REG_ERAY_RDHS1_CYC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDHS1_CYC_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_RDHS1_CHA (RH) */
#define RBA_REG_ERAY_RDHS1_CHA_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDHS1_CHA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_CHB (RH) */
#define RBA_REG_ERAY_RDHS1_CHB_POS                                         RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_RDHS1_CHB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_CFG (RH) */
#define RBA_REG_ERAY_RDHS1_CFG_POS                                         RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_RDHS1_CFG_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_PPIT (RH) */
#define RBA_REG_ERAY_RDHS1_PPIT_POS                                        RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_RDHS1_PPIT_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_TXM (RH) */
#define RBA_REG_ERAY_RDHS1_TXM_POS                                         RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_RDHS1_TXM_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_MBI (RH) */
#define RBA_REG_ERAY_RDHS1_MBI_POS                                         RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_RDHS1_MBI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS2_CRC (RH) */
#define RBA_REG_ERAY_RDHS2_CRC_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDHS2_CRC_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_RDHS2_PLC (RH) */
#define RBA_REG_ERAY_RDHS2_PLC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDHS2_PLC_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_RDHS2_PLR (RH) */
#define RBA_REG_ERAY_RDHS2_PLR_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDHS2_PLR_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_RDHS3_DP (RH) */
#define RBA_REG_ERAY_RDHS3_DP_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDHS3_DP_LEN                                          RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_RDHS3_RCC (RH) */
#define RBA_REG_ERAY_RDHS3_RCC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDHS3_RCC_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_RDHS3_RCI (RH) */
#define RBA_REG_ERAY_RDHS3_RCI_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDHS3_RCI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS3_SFI (RH) */
#define RBA_REG_ERAY_RDHS3_SFI_POS                                         RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_RDHS3_SFI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS3_SYN (RH) */
#define RBA_REG_ERAY_RDHS3_SYN_POS                                         RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_RDHS3_SYN_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS3_NFI (RH) */
#define RBA_REG_ERAY_RDHS3_NFI_POS                                         RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_RDHS3_NFI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS3_PPI (RH) */
#define RBA_REG_ERAY_RDHS3_PPI_POS                                         RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_RDHS3_PPI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS3_RES (RH) */
#define RBA_REG_ERAY_RDHS3_RES_POS                                         RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_RDHS3_RES_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_VFRA (RH) */
#define RBA_REG_ERAY_MBS_VFRA_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MBS_VFRA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_VFRB (RH) */
#define RBA_REG_ERAY_MBS_VFRB_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MBS_VFRB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SEOA (RH) */
#define RBA_REG_ERAY_MBS_SEOA_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MBS_SEOA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SEOB (RH) */
#define RBA_REG_ERAY_MBS_SEOB_POS                                          RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MBS_SEOB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_CEOA (RH) */
#define RBA_REG_ERAY_MBS_CEOA_POS                                          RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MBS_CEOA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_CEOB (RH) */
#define RBA_REG_ERAY_MBS_CEOB_POS                                          RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MBS_CEOB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SVOA (RH) */
#define RBA_REG_ERAY_MBS_SVOA_POS                                          RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MBS_SVOA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SVOB (RH) */
#define RBA_REG_ERAY_MBS_SVOB_POS                                          RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MBS_SVOB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_TCIA (RH) */
#define RBA_REG_ERAY_MBS_TCIA_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MBS_TCIA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_TCIB (RH) */
#define RBA_REG_ERAY_MBS_TCIB_POS                                          RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MBS_TCIB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_ESA (RH) */
#define RBA_REG_ERAY_MBS_ESA_POS                                           RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MBS_ESA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_ESB (RH) */
#define RBA_REG_ERAY_MBS_ESB_POS                                           RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MBS_ESB_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_MLST (RH) */
#define RBA_REG_ERAY_MBS_MLST_POS                                          RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MBS_MLST_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_FTA (RH) */
#define RBA_REG_ERAY_MBS_FTA_POS                                           RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MBS_FTA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_FTB (RH) */
#define RBA_REG_ERAY_MBS_FTB_POS                                           RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MBS_FTB_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_CCS (RH) */
#define RBA_REG_ERAY_MBS_CCS_POS                                           RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MBS_CCS_LEN                                           RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_MBS_RCIS (RH) */
#define RBA_REG_ERAY_MBS_RCIS_POS                                          RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MBS_RCIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SFIS (RH) */
#define RBA_REG_ERAY_MBS_SFIS_POS                                          RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MBS_SFIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SYNS (RH) */
#define RBA_REG_ERAY_MBS_SYNS_POS                                          RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MBS_SYNS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_NFIS (RH) */
#define RBA_REG_ERAY_MBS_NFIS_POS                                          RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MBS_NFIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_PPIS (RH) */
#define RBA_REG_ERAY_MBS_PPIS_POS                                          RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MBS_PPIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_RESS (RH) */
#define RBA_REG_ERAY_MBS_RESS_POS                                          RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MBS_RESS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCM_RHSS (RWH) */
#define RBA_REG_ERAY_OBCM_RHSS_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OBCM_RHSS_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCM_RDSS (RWH) */
#define RBA_REG_ERAY_OBCM_RDSS_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_OBCM_RDSS_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCM_RHSH (RH) */
#define RBA_REG_ERAY_OBCM_RHSH_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_OBCM_RHSH_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCM_RDSH (RH) */
#define RBA_REG_ERAY_OBCM_RDSH_POS                                         RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_OBCM_RDSH_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCR_OBRS (RW) */
#define RBA_REG_ERAY_OBCR_OBRS_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OBCR_OBRS_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_OBCR_VIEW (RW) */
#define RBA_REG_ERAY_OBCR_VIEW_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_OBCR_VIEW_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCR_REQ (RW) */
#define RBA_REG_ERAY_OBCR_REQ_POS                                          RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_OBCR_REQ_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCR_OBSYS (RH) */
#define RBA_REG_ERAY_OBCR_OBSYS_POS                                        RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OBCR_OBSYS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCR_OBRH (RH) */
#define RBA_REG_ERAY_OBCR_OBRH_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_OBCR_OBRH_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_OTSS_OTGB0 (RW) */
#define RBA_REG_ERAY_OTSS_OTGB0_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OTSS_OTGB0_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_OTSS_OTGB1 (RW) */
#define RBA_REG_ERAY_OTSS_OTGB1_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_OTSS_OTGB1_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_OTSS_OTGB2 (RW) */
#define RBA_REG_ERAY_OTSS_OTGB2_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_OTSS_OTGB2_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OCS_SUS (RW) */
#define RBA_REG_ERAY_OCS_SUS_POS                                           RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_OCS_SUS_LEN                                           RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_OCS_SUS_P (W) */
#define RBA_REG_ERAY_OCS_SUS_P_POS                                         RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_OCS_SUS_P_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OCS_SUSSTA (RH) */
#define RBA_REG_ERAY_OCS_SUSSTA_POS                                        RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_OCS_SUSSTA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_KRSTCLR_CLR (W) */
#define RBA_REG_ERAY_KRSTCLR_CLR_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_KRSTCLR_CLR_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_KRST1_RST (RWH) */
#define RBA_REG_ERAY_KRST1_RST_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_KRST1_RST_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_KRST0_RST (RWH) */
#define RBA_REG_ERAY_KRST0_RST_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_KRST0_RST_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_KRST0_RSTSTAT (RW) */
#define RBA_REG_ERAY_KRST0_RSTSTAT_POS                                     RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_KRST0_RSTSTAT_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN0 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN0_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ACCEN0_EN0_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN1 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN1_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_ACCEN0_EN1_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN2 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN2_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_ACCEN0_EN2_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN3 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN3_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_ACCEN0_EN3_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN4 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN4_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_ACCEN0_EN4_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN5 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN5_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_ACCEN0_EN5_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN6 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN6_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_ACCEN0_EN6_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN7 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN7_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_ACCEN0_EN7_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN8 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN8_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_ACCEN0_EN8_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN9 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN9_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_ACCEN0_EN9_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN10 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN10_POS                                       RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_ACCEN0_EN10_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN11 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN11_POS                                       RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_ACCEN0_EN11_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN12 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN12_POS                                       RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_ACCEN0_EN12_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN13 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN13_POS                                       RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_ACCEN0_EN13_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN14 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN14_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ACCEN0_EN14_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN15 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN15_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ACCEN0_EN15_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN16 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN16_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_ACCEN0_EN16_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN17 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN17_POS                                       RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_ACCEN0_EN17_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN18 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN18_POS                                       RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_ACCEN0_EN18_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN19 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN19_POS                                       RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_ACCEN0_EN19_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN20 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN20_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_ACCEN0_EN20_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN21 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN21_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_ACCEN0_EN21_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN22 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN22_POS                                       RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_ACCEN0_EN22_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN23 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN23_POS                                       RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_ACCEN0_EN23_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN24 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN24_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_ACCEN0_EN24_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN25 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN25_POS                                       RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_ACCEN0_EN25_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN26 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN26_POS                                       RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_ACCEN0_EN26_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN27 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN27_POS                                       RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_ACCEN0_EN27_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN28 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN28_POS                                       RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_ACCEN0_EN28_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN29 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN29_POS                                       RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_ACCEN0_EN29_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN30 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN30_POS                                       RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_ACCEN0_EN30_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN31 (RW) */
#define RBA_REG_ERAY_ACCEN0_EN31_POS                                       RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_ACCEN0_EN31_LEN                                       RBA_REG_ERAY_UL(1)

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
