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

#ifndef RBA_ERAY_IFX_DEV3_H
#define RBA_ERAY_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_ERAY_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module ERAY on TC27xA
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

/* RBA_REG_ERAY_CLC_DISR (rw) */
#define RBA_REG_ERAY_CLC_DISR_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CLC_DISR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CLC_DISS (rh) */
#define RBA_REG_ERAY_CLC_DISS_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_CLC_DISS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CLC_EDIS (rw) */
#define RBA_REG_ERAY_CLC_EDIS_POS                                          RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_CLC_EDIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CLC_RMC (rw) */
#define RBA_REG_ERAY_CLC_RMC_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_CLC_RMC_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_CUST1_INT0 (rwh) */
#define RBA_REG_ERAY_CUST1_INT0_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CUST1_INT0_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_OEN (rw) */
#define RBA_REG_ERAY_CUST1_OEN_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_CUST1_OEN_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_IEN (rw) */
#define RBA_REG_ERAY_CUST1_IEN_POS                                         RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_CUST1_IEN_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_IBFS (rh) */
#define RBA_REG_ERAY_CUST1_IBFS_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_CUST1_IBFS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_IBF1PAG (rw) */
#define RBA_REG_ERAY_CUST1_IBF1PAG_POS                                     RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_CUST1_IBF1PAG_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_IBF2PAG (rw) */
#define RBA_REG_ERAY_CUST1_IBF2PAG_POS                                     RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_CUST1_IBF2PAG_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CUST1_RISA (rw) */
#define RBA_REG_ERAY_CUST1_RISA_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_CUST1_RISA_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_CUST1_RISB (rw) */
#define RBA_REG_ERAY_CUST1_RISB_POS                                        RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_CUST1_RISB_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_CUST1_STPWTS (rw) */
#define RBA_REG_ERAY_CUST1_STPWTS_POS                                      RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_CUST1_STPWTS_LEN                                      RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_ID_MODREV (r) */
#define RBA_REG_ERAY_ID_MODREV_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ID_MODREV_LEN                                         RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_ID_MODTYPE (r) */
#define RBA_REG_ERAY_ID_MODTYPE_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_ID_MODTYPE_LEN                                        RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_ID_MODNUMBER (r) */
#define RBA_REG_ERAY_ID_MODNUMBER_POS                                      RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_ID_MODNUMBER_LEN                                      RBA_REG_ERAY_UL(16)

/* RBA_REG_ERAY_CUST3_TO (rw) */
#define RBA_REG_ERAY_CUST3_TO_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CUST3_TO_LEN                                          RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_TEST1_WRTEN (rw) */
#define RBA_REG_ERAY_TEST1_WRTEN_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_TEST1_WRTEN_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_ELBE (rw) */
#define RBA_REG_ERAY_TEST1_ELBE_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_TEST1_ELBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TMC (rw) */
#define RBA_REG_ERAY_TEST1_TMC_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_TEST1_TMC_LEN                                         RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_TEST1_AOA (rh) */
#define RBA_REG_ERAY_TEST1_AOA_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_TEST1_AOA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_AOB (rh) */
#define RBA_REG_ERAY_TEST1_AOB_POS                                         RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_TEST1_AOB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_RXA (rh) */
#define RBA_REG_ERAY_TEST1_RXA_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_TEST1_RXA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_RXB (rh) */
#define RBA_REG_ERAY_TEST1_RXB_POS                                         RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_TEST1_RXB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TXA (rwh) */
#define RBA_REG_ERAY_TEST1_TXA_POS                                         RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_TEST1_TXA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TXB (rwh) */
#define RBA_REG_ERAY_TEST1_TXB_POS                                         RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_TEST1_TXB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TXENA (rwh) */
#define RBA_REG_ERAY_TEST1_TXENA_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_TEST1_TXENA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_TXENB (rwh) */
#define RBA_REG_ERAY_TEST1_TXENB_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_TEST1_TXENB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_TEST1_CERA (rh) */
#define RBA_REG_ERAY_TEST1_CERA_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_TEST1_CERA_LEN                                        RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_TEST1_CERB (rh) */
#define RBA_REG_ERAY_TEST1_CERB_POS                                        RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_TEST1_CERB_LEN                                        RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_TEST2_RS (rw) */
#define RBA_REG_ERAY_TEST2_RS_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_TEST2_RS_LEN                                          RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_TEST2_SSEL (rw) */
#define RBA_REG_ERAY_TEST2_SSEL_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_TEST2_SSEL_LEN                                        RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_TEST2_WRECC (rw) */
#define RBA_REG_ERAY_TEST2_WRECC_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_TEST2_WRECC_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_LCK_CLK (w) */
#define RBA_REG_ERAY_LCK_CLK_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_LCK_CLK_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_LCK_TMK (w) */
#define RBA_REG_ERAY_LCK_TMK_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_LCK_TMK_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_EIR_PEMC (rwh) */
#define RBA_REG_ERAY_EIR_PEMC_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_EIR_PEMC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_CNA (rwh) */
#define RBA_REG_ERAY_EIR_CNA_POS                                           RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_EIR_CNA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_SFBM (rwh) */
#define RBA_REG_ERAY_EIR_SFBM_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_EIR_SFBM_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_SFO (rwh) */
#define RBA_REG_ERAY_EIR_SFO_POS                                           RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_EIR_SFO_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_CCF (rwh) */
#define RBA_REG_ERAY_EIR_CCF_POS                                           RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_EIR_CCF_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_CCL (rwh) */
#define RBA_REG_ERAY_EIR_CCL_POS                                           RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_EIR_CCL_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_EERR (rh) */
#define RBA_REG_ERAY_EIR_EERR_POS                                          RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_EIR_EERR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_RFO (rh) */
#define RBA_REG_ERAY_EIR_RFO_POS                                           RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_EIR_RFO_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_EFA (rwh) */
#define RBA_REG_ERAY_EIR_EFA_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_EIR_EFA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_IIBA (rwh) */
#define RBA_REG_ERAY_EIR_IIBA_POS                                          RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_EIR_IIBA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_IOBA (rwh) */
#define RBA_REG_ERAY_EIR_IOBA_POS                                          RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_EIR_IOBA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_MHF (rwh) */
#define RBA_REG_ERAY_EIR_MHF_POS                                           RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_EIR_MHF_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_EDA (rwh) */
#define RBA_REG_ERAY_EIR_EDA_POS                                           RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_EIR_EDA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_LTVA (rwh) */
#define RBA_REG_ERAY_EIR_LTVA_POS                                          RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_EIR_LTVA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_TABA (rwh) */
#define RBA_REG_ERAY_EIR_TABA_POS                                          RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_EIR_TABA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_EDB (rwh) */
#define RBA_REG_ERAY_EIR_EDB_POS                                           RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_EIR_EDB_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_LTVB (rwh) */
#define RBA_REG_ERAY_EIR_LTVB_POS                                          RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_EIR_LTVB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIR_TABB (rwh) */
#define RBA_REG_ERAY_EIR_TABB_POS                                          RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_EIR_TABB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_WST (rwh) */
#define RBA_REG_ERAY_SIR_WST_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SIR_WST_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_CAS (rwh) */
#define RBA_REG_ERAY_SIR_CAS_POS                                           RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SIR_CAS_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_CYCS (rwh) */
#define RBA_REG_ERAY_SIR_CYCS_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SIR_CYCS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TXI (rwh) */
#define RBA_REG_ERAY_SIR_TXI_POS                                           RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SIR_TXI_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_RXI (rwh) */
#define RBA_REG_ERAY_SIR_RXI_POS                                           RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SIR_RXI_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_RFNE (rh) */
#define RBA_REG_ERAY_SIR_RFNE_POS                                          RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SIR_RFNE_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_RFCL (rh) */
#define RBA_REG_ERAY_SIR_RFCL_POS                                          RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SIR_RFCL_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_NMVC (rwh) */
#define RBA_REG_ERAY_SIR_NMVC_POS                                          RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SIR_NMVC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TI0 (rwh) */
#define RBA_REG_ERAY_SIR_TI0_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SIR_TI0_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TI1 (rwh) */
#define RBA_REG_ERAY_SIR_TI1_POS                                           RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SIR_TI1_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TIBC (rwh) */
#define RBA_REG_ERAY_SIR_TIBC_POS                                          RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SIR_TIBC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_TOBC (rwh) */
#define RBA_REG_ERAY_SIR_TOBC_POS                                          RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SIR_TOBC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_SWE (rwh) */
#define RBA_REG_ERAY_SIR_SWE_POS                                           RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SIR_SWE_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_SUCS (rwh) */
#define RBA_REG_ERAY_SIR_SUCS_POS                                          RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_SIR_SUCS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_MBSI (rwh) */
#define RBA_REG_ERAY_SIR_MBSI_POS                                          RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_SIR_MBSI_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_SDS (rwh) */
#define RBA_REG_ERAY_SIR_SDS_POS                                           RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_SIR_SDS_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_WUPA (rwh) */
#define RBA_REG_ERAY_SIR_WUPA_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SIR_WUPA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_MTSA (rwh) */
#define RBA_REG_ERAY_SIR_MTSA_POS                                          RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SIR_MTSA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_WUPB (rwh) */
#define RBA_REG_ERAY_SIR_WUPB_POS                                          RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SIR_WUPB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIR_MTSB (rwh) */
#define RBA_REG_ERAY_SIR_MTSB_POS                                          RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SIR_MTSB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_PEMCL (rw) */
#define RBA_REG_ERAY_EILS_PEMCL_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_EILS_PEMCL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_CNAL (rw) */
#define RBA_REG_ERAY_EILS_CNAL_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_EILS_CNAL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_SFBML (rw) */
#define RBA_REG_ERAY_EILS_SFBML_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_EILS_SFBML_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_SFOL (rw) */
#define RBA_REG_ERAY_EILS_SFOL_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_EILS_SFOL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_CCFL (rw) */
#define RBA_REG_ERAY_EILS_CCFL_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_EILS_CCFL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_CCLL (rw) */
#define RBA_REG_ERAY_EILS_CCLL_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_EILS_CCLL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_EERRL (rw) */
#define RBA_REG_ERAY_EILS_EERRL_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_EILS_EERRL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_RFOL (rw) */
#define RBA_REG_ERAY_EILS_RFOL_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_EILS_RFOL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_EFAL (rw) */
#define RBA_REG_ERAY_EILS_EFAL_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_EILS_EFAL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_IIBAL (rw) */
#define RBA_REG_ERAY_EILS_IIBAL_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_EILS_IIBAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_IOBAL (rw) */
#define RBA_REG_ERAY_EILS_IOBAL_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_EILS_IOBAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_MHFL (rw) */
#define RBA_REG_ERAY_EILS_MHFL_POS                                         RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_EILS_MHFL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_EDAL (rw) */
#define RBA_REG_ERAY_EILS_EDAL_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_EILS_EDAL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_LTVAL (rw) */
#define RBA_REG_ERAY_EILS_LTVAL_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_EILS_LTVAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_TABAL (rw) */
#define RBA_REG_ERAY_EILS_TABAL_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_EILS_TABAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_EDBL (rw) */
#define RBA_REG_ERAY_EILS_EDBL_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_EILS_EDBL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_LTVBL (rw) */
#define RBA_REG_ERAY_EILS_LTVBL_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_EILS_LTVBL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EILS_TABBL (rw) */
#define RBA_REG_ERAY_EILS_TABBL_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_EILS_TABBL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_WSTL (rw) */
#define RBA_REG_ERAY_SILS_WSTL_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SILS_WSTL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_CASL (rw) */
#define RBA_REG_ERAY_SILS_CASL_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SILS_CASL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_CYCSL (rw) */
#define RBA_REG_ERAY_SILS_CYCSL_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SILS_CYCSL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TXIL (rw) */
#define RBA_REG_ERAY_SILS_TXIL_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SILS_TXIL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_RXIL (rw) */
#define RBA_REG_ERAY_SILS_RXIL_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SILS_RXIL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_RFNEL (rw) */
#define RBA_REG_ERAY_SILS_RFNEL_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SILS_RFNEL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_RFCLL (rw) */
#define RBA_REG_ERAY_SILS_RFCLL_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SILS_RFCLL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_NMVCL (rw) */
#define RBA_REG_ERAY_SILS_NMVCL_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SILS_NMVCL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TI0L (rw) */
#define RBA_REG_ERAY_SILS_TI0L_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SILS_TI0L_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TI1L (rw) */
#define RBA_REG_ERAY_SILS_TI1L_POS                                         RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SILS_TI1L_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TIBCL (rw) */
#define RBA_REG_ERAY_SILS_TIBCL_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SILS_TIBCL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_TOBCL (rw) */
#define RBA_REG_ERAY_SILS_TOBCL_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SILS_TOBCL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_SWEL (rw) */
#define RBA_REG_ERAY_SILS_SWEL_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SILS_SWEL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_SUCSL (rw) */
#define RBA_REG_ERAY_SILS_SUCSL_POS                                        RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_SILS_SUCSL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_MBSIL (rw) */
#define RBA_REG_ERAY_SILS_MBSIL_POS                                        RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_SILS_MBSIL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_SDSL (rw) */
#define RBA_REG_ERAY_SILS_SDSL_POS                                         RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_SILS_SDSL_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_WUPAL (rw) */
#define RBA_REG_ERAY_SILS_WUPAL_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SILS_WUPAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_MTSAL (rw) */
#define RBA_REG_ERAY_SILS_MTSAL_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SILS_MTSAL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_WUPBL (rw) */
#define RBA_REG_ERAY_SILS_WUPBL_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SILS_WUPBL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SILS_MTSBL (rw) */
#define RBA_REG_ERAY_SILS_MTSBL_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SILS_MTSBL_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_PEMCE (rwh) */
#define RBA_REG_ERAY_EIES_PEMCE_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_EIES_PEMCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_CNAE (rwh) */
#define RBA_REG_ERAY_EIES_CNAE_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_EIES_CNAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_SFBME (rwh) */
#define RBA_REG_ERAY_EIES_SFBME_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_EIES_SFBME_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_SFOE (rwh) */
#define RBA_REG_ERAY_EIES_SFOE_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_EIES_SFOE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_CCFE (rwh) */
#define RBA_REG_ERAY_EIES_CCFE_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_EIES_CCFE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_CCLE (rwh) */
#define RBA_REG_ERAY_EIES_CCLE_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_EIES_CCLE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_EERRE (rwh) */
#define RBA_REG_ERAY_EIES_EERRE_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_EIES_EERRE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_RFOE (rwh) */
#define RBA_REG_ERAY_EIES_RFOE_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_EIES_RFOE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_EFAE (rwh) */
#define RBA_REG_ERAY_EIES_EFAE_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_EIES_EFAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_IIBAE (rwh) */
#define RBA_REG_ERAY_EIES_IIBAE_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_EIES_IIBAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_IOBAE (rwh) */
#define RBA_REG_ERAY_EIES_IOBAE_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_EIES_IOBAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_MHFE (rwh) */
#define RBA_REG_ERAY_EIES_MHFE_POS                                         RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_EIES_MHFE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_EDAE (rwh) */
#define RBA_REG_ERAY_EIES_EDAE_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_EIES_EDAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_LTVAE (rwh) */
#define RBA_REG_ERAY_EIES_LTVAE_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_EIES_LTVAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_TABAE (rwh) */
#define RBA_REG_ERAY_EIES_TABAE_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_EIES_TABAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_EDBE (rwh) */
#define RBA_REG_ERAY_EIES_EDBE_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_EIES_EDBE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_LTVBE (rwh) */
#define RBA_REG_ERAY_EIES_LTVBE_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_EIES_LTVBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIES_TABBE (rwh) */
#define RBA_REG_ERAY_EIES_TABBE_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_EIES_TABBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_PEMCE (rwh) */
#define RBA_REG_ERAY_EIER_PEMCE_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_EIER_PEMCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_CNAE (rwh) */
#define RBA_REG_ERAY_EIER_CNAE_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_EIER_CNAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_SFBME (rwh) */
#define RBA_REG_ERAY_EIER_SFBME_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_EIER_SFBME_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_SFOE (rwh) */
#define RBA_REG_ERAY_EIER_SFOE_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_EIER_SFOE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_CCFE (rwh) */
#define RBA_REG_ERAY_EIER_CCFE_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_EIER_CCFE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_CCLE (rwh) */
#define RBA_REG_ERAY_EIER_CCLE_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_EIER_CCLE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_EERRE (rwh) */
#define RBA_REG_ERAY_EIER_EERRE_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_EIER_EERRE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_RFOE (rwh) */
#define RBA_REG_ERAY_EIER_RFOE_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_EIER_RFOE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_EFAE (rwh) */
#define RBA_REG_ERAY_EIER_EFAE_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_EIER_EFAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_IIBAE (rwh) */
#define RBA_REG_ERAY_EIER_IIBAE_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_EIER_IIBAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_IOBAE (rwh) */
#define RBA_REG_ERAY_EIER_IOBAE_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_EIER_IOBAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_MHFE (rwh) */
#define RBA_REG_ERAY_EIER_MHFE_POS                                         RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_EIER_MHFE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_EDAE (rwh) */
#define RBA_REG_ERAY_EIER_EDAE_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_EIER_EDAE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_LTVAE (rwh) */
#define RBA_REG_ERAY_EIER_LTVAE_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_EIER_LTVAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_TABAE (rwh) */
#define RBA_REG_ERAY_EIER_TABAE_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_EIER_TABAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_EDBE (rwh) */
#define RBA_REG_ERAY_EIER_EDBE_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_EIER_EDBE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_LTVBE (rwh) */
#define RBA_REG_ERAY_EIER_LTVBE_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_EIER_LTVBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_EIER_TABBE (rwh) */
#define RBA_REG_ERAY_EIER_TABBE_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_EIER_TABBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_WSTE (rwh) */
#define RBA_REG_ERAY_SIES_WSTE_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SIES_WSTE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_CASE (rwh) */
#define RBA_REG_ERAY_SIES_CASE_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SIES_CASE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_CYCSE (rwh) */
#define RBA_REG_ERAY_SIES_CYCSE_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SIES_CYCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TXIE (rwh) */
#define RBA_REG_ERAY_SIES_TXIE_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SIES_TXIE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_RXIE (rwh) */
#define RBA_REG_ERAY_SIES_RXIE_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SIES_RXIE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_RFNEE (rwh) */
#define RBA_REG_ERAY_SIES_RFNEE_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SIES_RFNEE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_RFCLE (rwh) */
#define RBA_REG_ERAY_SIES_RFCLE_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SIES_RFCLE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_NMVCE (rwh) */
#define RBA_REG_ERAY_SIES_NMVCE_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SIES_NMVCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TI0E (rwh) */
#define RBA_REG_ERAY_SIES_TI0E_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SIES_TI0E_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TI1E (rwh) */
#define RBA_REG_ERAY_SIES_TI1E_POS                                         RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SIES_TI1E_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TIBCE (rwh) */
#define RBA_REG_ERAY_SIES_TIBCE_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SIES_TIBCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_TOBCE (rwh) */
#define RBA_REG_ERAY_SIES_TOBCE_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SIES_TOBCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_SWEE (rwh) */
#define RBA_REG_ERAY_SIES_SWEE_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SIES_SWEE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_SUCSE (rwh) */
#define RBA_REG_ERAY_SIES_SUCSE_POS                                        RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_SIES_SUCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_MBSIE (rwh) */
#define RBA_REG_ERAY_SIES_MBSIE_POS                                        RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_SIES_MBSIE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_SDSE (rwh) */
#define RBA_REG_ERAY_SIES_SDSE_POS                                         RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_SIES_SDSE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_WUPAE (rwh) */
#define RBA_REG_ERAY_SIES_WUPAE_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SIES_WUPAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_MTSAE (rwh) */
#define RBA_REG_ERAY_SIES_MTSAE_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SIES_MTSAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_WUPBE (rwh) */
#define RBA_REG_ERAY_SIES_WUPBE_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SIES_WUPBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIES_MTSBE (rwh) */
#define RBA_REG_ERAY_SIES_MTSBE_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SIES_MTSBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_WSTE (rwh) */
#define RBA_REG_ERAY_SIER_WSTE_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SIER_WSTE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_CASE (rwh) */
#define RBA_REG_ERAY_SIER_CASE_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SIER_CASE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_CYCSE (rwh) */
#define RBA_REG_ERAY_SIER_CYCSE_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SIER_CYCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TXIE (rwh) */
#define RBA_REG_ERAY_SIER_TXIE_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SIER_TXIE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_RXIE (rwh) */
#define RBA_REG_ERAY_SIER_RXIE_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SIER_RXIE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_RFNEE (rwh) */
#define RBA_REG_ERAY_SIER_RFNEE_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SIER_RFNEE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_RFCLE (rwh) */
#define RBA_REG_ERAY_SIER_RFCLE_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SIER_RFCLE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_NMVCE (rwh) */
#define RBA_REG_ERAY_SIER_NMVCE_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SIER_NMVCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TI0E (rwh) */
#define RBA_REG_ERAY_SIER_TI0E_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SIER_TI0E_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TI1E (rwh) */
#define RBA_REG_ERAY_SIER_TI1E_POS                                         RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SIER_TI1E_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TIBCE (rwh) */
#define RBA_REG_ERAY_SIER_TIBCE_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SIER_TIBCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_TOBCE (rwh) */
#define RBA_REG_ERAY_SIER_TOBCE_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SIER_TOBCE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_SWEE (rwh) */
#define RBA_REG_ERAY_SIER_SWEE_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SIER_SWEE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_SUCSE (rwh) */
#define RBA_REG_ERAY_SIER_SUCSE_POS                                        RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_SIER_SUCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_MBSIE (rwh) */
#define RBA_REG_ERAY_SIER_MBSIE_POS                                        RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_SIER_MBSIE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_SDSE (rwh) */
#define RBA_REG_ERAY_SIER_SDSE_POS                                         RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_SIER_SDSE_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_WUPAE (rwh) */
#define RBA_REG_ERAY_SIER_WUPAE_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SIER_WUPAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_MTSAE (rwh) */
#define RBA_REG_ERAY_SIER_MTSAE_POS                                        RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SIER_MTSAE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_WUPBE (rwh) */
#define RBA_REG_ERAY_SIER_WUPBE_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SIER_WUPBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SIER_MTSBE (rwh) */
#define RBA_REG_ERAY_SIER_MTSBE_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SIER_MTSBE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ILE_EINT0 (rw) */
#define RBA_REG_ERAY_ILE_EINT0_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ILE_EINT0_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ILE_EINT1 (rw) */
#define RBA_REG_ERAY_ILE_EINT1_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_ILE_EINT1_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T0C_T0RC (rwh) */
#define RBA_REG_ERAY_T0C_T0RC_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_T0C_T0RC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T0C_T0MS (rw) */
#define RBA_REG_ERAY_T0C_T0MS_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_T0C_T0MS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T0C_T0CC (rw) */
#define RBA_REG_ERAY_T0C_T0CC_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_T0C_T0CC_LEN                                          RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_T0C_T0MO (rw) */
#define RBA_REG_ERAY_T0C_T0MO_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_T0C_T0MO_LEN                                          RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_T1C_T1RC (rwh) */
#define RBA_REG_ERAY_T1C_T1RC_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_T1C_T1RC_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T1C_T1MS (rw) */
#define RBA_REG_ERAY_T1C_T1MS_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_T1C_T1MS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_T1C_T1MC (rw) */
#define RBA_REG_ERAY_T1C_T1MC_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_T1C_T1MC_LEN                                          RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_STPW1_ESWT (rwh) */
#define RBA_REG_ERAY_STPW1_ESWT_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_STPW1_ESWT_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_SWMS (rw) */
#define RBA_REG_ERAY_STPW1_SWMS_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_STPW1_SWMS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_EDGE (rw) */
#define RBA_REG_ERAY_STPW1_EDGE_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_STPW1_EDGE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_SSWT (rwh) */
#define RBA_REG_ERAY_STPW1_SSWT_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_STPW1_SSWT_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_EETP (rw) */
#define RBA_REG_ERAY_STPW1_EETP_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_STPW1_EETP_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_EINT0 (rw) */
#define RBA_REG_ERAY_STPW1_EINT0_POS                                       RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_STPW1_EINT0_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_EINT1 (rw) */
#define RBA_REG_ERAY_STPW1_EINT1_POS                                       RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_STPW1_EINT1_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_STPW1_SCCV (rh) */
#define RBA_REG_ERAY_STPW1_SCCV_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_STPW1_SCCV_LEN                                        RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_STPW1_SMTV (rh) */
#define RBA_REG_ERAY_STPW1_SMTV_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_STPW1_SMTV_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_STPW2_SSCVA (rh) */
#define RBA_REG_ERAY_STPW2_SSCVA_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_STPW2_SSCVA_LEN                                       RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_STPW2_SSCVB (rh) */
#define RBA_REG_ERAY_STPW2_SSCVB_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_STPW2_SSCVB_LEN                                       RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_SUCC1_CMD (rwh) */
#define RBA_REG_ERAY_SUCC1_CMD_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SUCC1_CMD_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SUCC1_PBSY (rh) */
#define RBA_REG_ERAY_SUCC1_PBSY_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SUCC1_PBSY_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_TXST (rw) */
#define RBA_REG_ERAY_SUCC1_TXST_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SUCC1_TXST_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_TXSY (rw) */
#define RBA_REG_ERAY_SUCC1_TXSY_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SUCC1_TXSY_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_CSA (rw) */
#define RBA_REG_ERAY_SUCC1_CSA_POS                                         RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SUCC1_CSA_LEN                                         RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_SUCC1_PTA (rw) */
#define RBA_REG_ERAY_SUCC1_PTA_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SUCC1_PTA_LEN                                         RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_SUCC1_WUCS (rw) */
#define RBA_REG_ERAY_SUCC1_WUCS_POS                                        RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_SUCC1_WUCS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_TSM (rw) */
#define RBA_REG_ERAY_SUCC1_TSM_POS                                         RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_SUCC1_TSM_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_HCSE (rw) */
#define RBA_REG_ERAY_SUCC1_HCSE_POS                                        RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_SUCC1_HCSE_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_MTSA (rw) */
#define RBA_REG_ERAY_SUCC1_MTSA_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SUCC1_MTSA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_MTSB (rw) */
#define RBA_REG_ERAY_SUCC1_MTSB_POS                                        RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_SUCC1_MTSB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_CCHA (rw) */
#define RBA_REG_ERAY_SUCC1_CCHA_POS                                        RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_SUCC1_CCHA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC1_CCHB (rw) */
#define RBA_REG_ERAY_SUCC1_CCHB_POS                                        RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_SUCC1_CCHB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SUCC2_LT (rw) */
#define RBA_REG_ERAY_SUCC2_LT_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SUCC2_LT_LEN                                          RBA_REG_ERAY_UL(21)

/* RBA_REG_ERAY_SUCC2_LTN (rw) */
#define RBA_REG_ERAY_SUCC2_LTN_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_SUCC2_LTN_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SUCC3_WCP (rw) */
#define RBA_REG_ERAY_SUCC3_WCP_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SUCC3_WCP_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SUCC3_WCF (rw) */
#define RBA_REG_ERAY_SUCC3_WCF_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SUCC3_WCF_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_NEMC_NML (rw) */
#define RBA_REG_ERAY_NEMC_NML_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NEMC_NML_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_PRTC1_TSST (rw) */
#define RBA_REG_ERAY_PRTC1_TSST_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_PRTC1_TSST_LEN                                        RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_PRTC1_CASM (rw) */
#define RBA_REG_ERAY_PRTC1_CASM_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_PRTC1_CASM_LEN                                        RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_PRTC1_SPP (rw) */
#define RBA_REG_ERAY_PRTC1_SPP_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_PRTC1_SPP_LEN                                         RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_PRTC1_BRP (rw) */
#define RBA_REG_ERAY_PRTC1_BRP_POS                                         RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_PRTC1_BRP_LEN                                         RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_PRTC1_RXW (rw) */
#define RBA_REG_ERAY_PRTC1_RXW_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_PRTC1_RXW_LEN                                         RBA_REG_ERAY_UL(9)

/* RBA_REG_ERAY_PRTC1_RWP (rw) */
#define RBA_REG_ERAY_PRTC1_RWP_POS                                         RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_PRTC1_RWP_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_PRTC2_RXI (rw) */
#define RBA_REG_ERAY_PRTC2_RXI_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_PRTC2_RXI_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_PRTC2_RXL (rw) */
#define RBA_REG_ERAY_PRTC2_RXL_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_PRTC2_RXL_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_PRTC2_TXI (rw) */
#define RBA_REG_ERAY_PRTC2_TXI_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_PRTC2_TXI_LEN                                         RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_PRTC2_TXL (rw) */
#define RBA_REG_ERAY_PRTC2_TXL_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_PRTC2_TXL_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_MHDC_SFDL (rw) */
#define RBA_REG_ERAY_MHDC_SFDL_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MHDC_SFDL_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_MHDC_SLT (rw) */
#define RBA_REG_ERAY_MHDC_SLT_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MHDC_SLT_LEN                                          RBA_REG_ERAY_UL(13)

/* RBA_REG_ERAY_GTUC01_UT (rw) */
#define RBA_REG_ERAY_GTUC01_UT_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC01_UT_LEN                                         RBA_REG_ERAY_UL(20)

/* RBA_REG_ERAY_GTUC02_MPC (rw) */
#define RBA_REG_ERAY_GTUC02_MPC_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC02_MPC_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_GTUC02_SNM (rw) */
#define RBA_REG_ERAY_GTUC02_SNM_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC02_SNM_LEN                                        RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_GTUC03_UIOA (rw) */
#define RBA_REG_ERAY_GTUC03_UIOA_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC03_UIOA_LEN                                       RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC03_UIOB (rw) */
#define RBA_REG_ERAY_GTUC03_UIOB_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_GTUC03_UIOB_LEN                                       RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC03_MIOA (rw) */
#define RBA_REG_ERAY_GTUC03_MIOA_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC03_MIOA_LEN                                       RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_GTUC03_MIOB (rw) */
#define RBA_REG_ERAY_GTUC03_MIOB_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_GTUC03_MIOB_LEN                                       RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_GTUC04_NIT (rw) */
#define RBA_REG_ERAY_GTUC04_NIT_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC04_NIT_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_GTUC04_OCS (rw) */
#define RBA_REG_ERAY_GTUC04_OCS_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC04_OCS_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_GTUC05_DCA (rw) */
#define RBA_REG_ERAY_GTUC05_DCA_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC05_DCA_LEN                                        RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC05_DCB (rw) */
#define RBA_REG_ERAY_GTUC05_DCB_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_GTUC05_DCB_LEN                                        RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC05_CDD (rw) */
#define RBA_REG_ERAY_GTUC05_CDD_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC05_CDD_LEN                                        RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_GTUC05_DEC (rw) */
#define RBA_REG_ERAY_GTUC05_DEC_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_GTUC05_DEC_LEN                                        RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_GTUC06_ASR (rw) */
#define RBA_REG_ERAY_GTUC06_ASR_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC06_ASR_LEN                                        RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_GTUC06_MOD (rw) */
#define RBA_REG_ERAY_GTUC06_MOD_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC06_MOD_LEN                                        RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_GTUC07_SSL (rw) */
#define RBA_REG_ERAY_GTUC07_SSL_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC07_SSL_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_GTUC07_NSS (rw) */
#define RBA_REG_ERAY_GTUC07_NSS_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC07_NSS_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_GTUC08_MSL (rw) */
#define RBA_REG_ERAY_GTUC08_MSL_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC08_MSL_LEN                                        RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_GTUC08_NMS (rw) */
#define RBA_REG_ERAY_GTUC08_NMS_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC08_NMS_LEN                                        RBA_REG_ERAY_UL(13)

/* RBA_REG_ERAY_GTUC09_APO (rw) */
#define RBA_REG_ERAY_GTUC09_APO_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC09_APO_LEN                                        RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_GTUC09_MAPO (rw) */
#define RBA_REG_ERAY_GTUC09_MAPO_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_GTUC09_MAPO_LEN                                       RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_GTUC09_DSI (rw) */
#define RBA_REG_ERAY_GTUC09_DSI_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC09_DSI_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_GTUC10_MOC (rw) */
#define RBA_REG_ERAY_GTUC10_MOC_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC10_MOC_LEN                                        RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_GTUC10_MRC (rw) */
#define RBA_REG_ERAY_GTUC10_MRC_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC10_MRC_LEN                                        RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_GTUC11_EOCC (rw) */
#define RBA_REG_ERAY_GTUC11_EOCC_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_GTUC11_EOCC_LEN                                       RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_GTUC11_ERCC (rw) */
#define RBA_REG_ERAY_GTUC11_ERCC_POS                                       RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_GTUC11_ERCC_LEN                                       RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_GTUC11_EOC (rw) */
#define RBA_REG_ERAY_GTUC11_EOC_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_GTUC11_EOC_LEN                                        RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_GTUC11_ERC (rw) */
#define RBA_REG_ERAY_GTUC11_ERC_POS                                        RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_GTUC11_ERC_LEN                                        RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_CCSV_POCS (rh) */
#define RBA_REG_ERAY_CCSV_POCS_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CCSV_POCS_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_CCSV_FSI (rh) */
#define RBA_REG_ERAY_CCSV_FSI_POS                                          RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_CCSV_FSI_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_HRQ (rh) */
#define RBA_REG_ERAY_CCSV_HRQ_POS                                          RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_CCSV_HRQ_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_SLM (rh) */
#define RBA_REG_ERAY_CCSV_SLM_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_CCSV_SLM_LEN                                          RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_CCSV_CSNI (rh) */
#define RBA_REG_ERAY_CCSV_CSNI_POS                                         RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_CCSV_CSNI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_CSAI (rh) */
#define RBA_REG_ERAY_CCSV_CSAI_POS                                         RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_CCSV_CSAI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_CSI (rh) */
#define RBA_REG_ERAY_CCSV_CSI_POS                                          RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_CCSV_CSI_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CCSV_WSV (rh) */
#define RBA_REG_ERAY_CCSV_WSV_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_CCSV_WSV_LEN                                          RBA_REG_ERAY_UL(3)

/* RBA_REG_ERAY_CCSV_RCA (rh) */
#define RBA_REG_ERAY_CCSV_RCA_POS                                          RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_CCSV_RCA_LEN                                          RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_CCSV_PSL (rh) */
#define RBA_REG_ERAY_CCSV_PSL_POS                                          RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_CCSV_PSL_LEN                                          RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_CCEV_CCFC (rh) */
#define RBA_REG_ERAY_CCEV_CCFC_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CCEV_CCFC_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_CCEV_ERRM (rh) */
#define RBA_REG_ERAY_CCEV_ERRM_POS                                         RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_CCEV_ERRM_LEN                                         RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_CCEV_PTAC (rh) */
#define RBA_REG_ERAY_CCEV_PTAC_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_CCEV_PTAC_LEN                                         RBA_REG_ERAY_UL(5)

/* RBA_REG_ERAY_SCV_SCCA (rh) */
#define RBA_REG_ERAY_SCV_SCCA_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SCV_SCCA_LEN                                          RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_SCV_SCCB (rh) */
#define RBA_REG_ERAY_SCV_SCCB_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SCV_SCCB_LEN                                          RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_MTCCV_MTV (rh) */
#define RBA_REG_ERAY_MTCCV_MTV_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MTCCV_MTV_LEN                                         RBA_REG_ERAY_UL(14)

/* RBA_REG_ERAY_MTCCV_CCV (rh) */
#define RBA_REG_ERAY_MTCCV_CCV_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MTCCV_CCV_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_RCV_RCV (rh) */
#define RBA_REG_ERAY_RCV_RCV_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RCV_RCV_LEN                                           RBA_REG_ERAY_UL(12)

/* RBA_REG_ERAY_OCV_OCV (rh) */
#define RBA_REG_ERAY_OCV_OCV_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OCV_OCV_LEN                                           RBA_REG_ERAY_UL(19)

/* RBA_REG_ERAY_SFS_VSAE (rh) */
#define RBA_REG_ERAY_SFS_VSAE_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SFS_VSAE_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SFS_VSAO (rh) */
#define RBA_REG_ERAY_SFS_VSAO_POS                                          RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SFS_VSAO_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SFS_VSBE (rh) */
#define RBA_REG_ERAY_SFS_VSBE_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SFS_VSBE_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SFS_VSBO (rh) */
#define RBA_REG_ERAY_SFS_VSBO_POS                                          RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_SFS_VSBO_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_SFS_MOCS (rh) */
#define RBA_REG_ERAY_SFS_MOCS_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_SFS_MOCS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SFS_OCLR (rh) */
#define RBA_REG_ERAY_SFS_OCLR_POS                                          RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_SFS_OCLR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SFS_MRCS (rh) */
#define RBA_REG_ERAY_SFS_MRCS_POS                                          RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_SFS_MRCS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SFS_RCLR (rh) */
#define RBA_REG_ERAY_SFS_RCLR_POS                                          RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_SFS_RCLR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SESA (rh) */
#define RBA_REG_ERAY_SWNIT_SESA_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_SWNIT_SESA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SBSA (rh) */
#define RBA_REG_ERAY_SWNIT_SBSA_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_SWNIT_SBSA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_TCSA (rh) */
#define RBA_REG_ERAY_SWNIT_TCSA_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_SWNIT_TCSA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SESB (rh) */
#define RBA_REG_ERAY_SWNIT_SESB_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_SWNIT_SESB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SBSB (rh) */
#define RBA_REG_ERAY_SWNIT_SBSB_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_SWNIT_SBSB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_TCSB (rh) */
#define RBA_REG_ERAY_SWNIT_TCSB_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_SWNIT_TCSB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_MTSA (rh) */
#define RBA_REG_ERAY_SWNIT_MTSA_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_SWNIT_MTSA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_MTSB (rh) */
#define RBA_REG_ERAY_SWNIT_MTSB_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_SWNIT_MTSB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SENA (rh) */
#define RBA_REG_ERAY_SWNIT_SENA_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_SWNIT_SENA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SBNA (rh) */
#define RBA_REG_ERAY_SWNIT_SBNA_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_SWNIT_SBNA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SENB (rh) */
#define RBA_REG_ERAY_SWNIT_SENB_POS                                        RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_SWNIT_SENB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_SWNIT_SBNB (rh) */
#define RBA_REG_ERAY_SWNIT_SBNB_POS                                        RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_SWNIT_SBNB_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_VFRA (rwh) */
#define RBA_REG_ERAY_ACS_VFRA_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ACS_VFRA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_SEDA (rwh) */
#define RBA_REG_ERAY_ACS_SEDA_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_ACS_SEDA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_CEDA (rwh) */
#define RBA_REG_ERAY_ACS_CEDA_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_ACS_CEDA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_CIA (rwh) */
#define RBA_REG_ERAY_ACS_CIA_POS                                           RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_ACS_CIA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_SBVA (rwh) */
#define RBA_REG_ERAY_ACS_SBVA_POS                                          RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_ACS_SBVA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_VFRB (rwh) */
#define RBA_REG_ERAY_ACS_VFRB_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_ACS_VFRB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_SEDB (rwh) */
#define RBA_REG_ERAY_ACS_SEDB_POS                                          RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_ACS_SEDB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_CEDB (rwh) */
#define RBA_REG_ERAY_ACS_CEDB_POS                                          RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_ACS_CEDB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_CIB (rwh) */
#define RBA_REG_ERAY_ACS_CIB_POS                                           RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_ACS_CIB_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACS_SBVB (rwh) */
#define RBA_REG_ERAY_ACS_SBVB_POS                                          RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_ACS_SBVB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID01_EID (rh) */
#define RBA_REG_ERAY_ESID01_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID01_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID01_RXEA (rh) */
#define RBA_REG_ERAY_ESID01_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID01_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID01_RXEB (rh) */
#define RBA_REG_ERAY_ESID01_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID01_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID02_EID (rh) */
#define RBA_REG_ERAY_ESID02_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID02_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID02_RXEA (rh) */
#define RBA_REG_ERAY_ESID02_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID02_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID02_RXEB (rh) */
#define RBA_REG_ERAY_ESID02_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID02_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID03_EID (rh) */
#define RBA_REG_ERAY_ESID03_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID03_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID03_RXEA (rh) */
#define RBA_REG_ERAY_ESID03_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID03_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID03_RXEB (rh) */
#define RBA_REG_ERAY_ESID03_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID03_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID04_EID (rh) */
#define RBA_REG_ERAY_ESID04_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID04_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID04_RXEA (rh) */
#define RBA_REG_ERAY_ESID04_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID04_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID04_RXEB (rh) */
#define RBA_REG_ERAY_ESID04_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID04_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID05_EID (rh) */
#define RBA_REG_ERAY_ESID05_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID05_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID05_RXEA (rh) */
#define RBA_REG_ERAY_ESID05_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID05_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID05_RXEB (rh) */
#define RBA_REG_ERAY_ESID05_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID05_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID06_EID (rh) */
#define RBA_REG_ERAY_ESID06_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID06_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID06_RXEA (rh) */
#define RBA_REG_ERAY_ESID06_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID06_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID06_RXEB (rh) */
#define RBA_REG_ERAY_ESID06_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID06_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID07_EID (rh) */
#define RBA_REG_ERAY_ESID07_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID07_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID07_RXEA (rh) */
#define RBA_REG_ERAY_ESID07_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID07_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID07_RXEB (rh) */
#define RBA_REG_ERAY_ESID07_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID07_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID08_EID (rh) */
#define RBA_REG_ERAY_ESID08_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID08_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID08_RXEA (rh) */
#define RBA_REG_ERAY_ESID08_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID08_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID08_RXEB (rh) */
#define RBA_REG_ERAY_ESID08_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID08_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID09_EID (rh) */
#define RBA_REG_ERAY_ESID09_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID09_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID09_RXEA (rh) */
#define RBA_REG_ERAY_ESID09_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID09_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID09_RXEB (rh) */
#define RBA_REG_ERAY_ESID09_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID09_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID10_EID (rh) */
#define RBA_REG_ERAY_ESID10_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID10_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID10_RXEA (rh) */
#define RBA_REG_ERAY_ESID10_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID10_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID10_RXEB (rh) */
#define RBA_REG_ERAY_ESID10_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID10_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID11_EID (rh) */
#define RBA_REG_ERAY_ESID11_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID11_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID11_RXEA (rh) */
#define RBA_REG_ERAY_ESID11_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID11_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID11_RXEB (rh) */
#define RBA_REG_ERAY_ESID11_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID11_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID12_EID (rh) */
#define RBA_REG_ERAY_ESID12_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID12_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID12_RXEA (rh) */
#define RBA_REG_ERAY_ESID12_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID12_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID12_RXEB (rh) */
#define RBA_REG_ERAY_ESID12_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID12_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID13_EID (rh) */
#define RBA_REG_ERAY_ESID13_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID13_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID13_RXEA (rh) */
#define RBA_REG_ERAY_ESID13_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID13_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID13_RXEB (rh) */
#define RBA_REG_ERAY_ESID13_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID13_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID14_EID (rh) */
#define RBA_REG_ERAY_ESID14_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID14_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID14_RXEA (rh) */
#define RBA_REG_ERAY_ESID14_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID14_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID14_RXEB (rh) */
#define RBA_REG_ERAY_ESID14_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID14_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID15_EID (rh) */
#define RBA_REG_ERAY_ESID15_EID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ESID15_EID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_ESID15_RXEA (rh) */
#define RBA_REG_ERAY_ESID15_RXEA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ESID15_RXEA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ESID15_RXEB (rh) */
#define RBA_REG_ERAY_ESID15_RXEB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ESID15_RXEB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID01_OID (rh) */
#define RBA_REG_ERAY_OSID01_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID01_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID01_RXOA (rh) */
#define RBA_REG_ERAY_OSID01_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID01_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID01_RXOB (rh) */
#define RBA_REG_ERAY_OSID01_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID01_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID02_OID (rh) */
#define RBA_REG_ERAY_OSID02_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID02_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID02_RXOA (rh) */
#define RBA_REG_ERAY_OSID02_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID02_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID02_RXOB (rh) */
#define RBA_REG_ERAY_OSID02_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID02_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID03_OID (rh) */
#define RBA_REG_ERAY_OSID03_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID03_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID03_RXOA (rh) */
#define RBA_REG_ERAY_OSID03_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID03_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID03_RXOB (rh) */
#define RBA_REG_ERAY_OSID03_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID03_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID04_OID (rh) */
#define RBA_REG_ERAY_OSID04_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID04_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID04_RXOA (rh) */
#define RBA_REG_ERAY_OSID04_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID04_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID04_RXOB (rh) */
#define RBA_REG_ERAY_OSID04_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID04_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID05_OID (rh) */
#define RBA_REG_ERAY_OSID05_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID05_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID05_RXOA (rh) */
#define RBA_REG_ERAY_OSID05_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID05_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID05_RXOB (rh) */
#define RBA_REG_ERAY_OSID05_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID05_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID06_OID (rh) */
#define RBA_REG_ERAY_OSID06_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID06_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID06_RXOA (rh) */
#define RBA_REG_ERAY_OSID06_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID06_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID06_RXOB (rh) */
#define RBA_REG_ERAY_OSID06_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID06_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID07_OID (rh) */
#define RBA_REG_ERAY_OSID07_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID07_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID07_RXOA (rh) */
#define RBA_REG_ERAY_OSID07_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID07_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID07_RXOB (rh) */
#define RBA_REG_ERAY_OSID07_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID07_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID08_OID (rh) */
#define RBA_REG_ERAY_OSID08_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID08_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID08_RXOA (rh) */
#define RBA_REG_ERAY_OSID08_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID08_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID08_RXOB (rh) */
#define RBA_REG_ERAY_OSID08_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID08_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID09_OID (rh) */
#define RBA_REG_ERAY_OSID09_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID09_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID09_RXOA (rh) */
#define RBA_REG_ERAY_OSID09_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID09_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID09_RXOB (rh) */
#define RBA_REG_ERAY_OSID09_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID09_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID10_OID (rh) */
#define RBA_REG_ERAY_OSID10_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID10_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID10_RXOA (rh) */
#define RBA_REG_ERAY_OSID10_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID10_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID10_RXOB (rh) */
#define RBA_REG_ERAY_OSID10_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID10_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID11_OID (rh) */
#define RBA_REG_ERAY_OSID11_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID11_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID11_RXOA (rh) */
#define RBA_REG_ERAY_OSID11_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID11_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID11_RXOB (rh) */
#define RBA_REG_ERAY_OSID11_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID11_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID12_OID (rh) */
#define RBA_REG_ERAY_OSID12_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID12_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID12_RXOA (rh) */
#define RBA_REG_ERAY_OSID12_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID12_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID12_RXOB (rh) */
#define RBA_REG_ERAY_OSID12_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID12_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID13_OID (rh) */
#define RBA_REG_ERAY_OSID13_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID13_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID13_RXOA (rh) */
#define RBA_REG_ERAY_OSID13_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID13_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID13_RXOB (rh) */
#define RBA_REG_ERAY_OSID13_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID13_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID14_OID (rh) */
#define RBA_REG_ERAY_OSID14_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID14_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID14_RXOA (rh) */
#define RBA_REG_ERAY_OSID14_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID14_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID14_RXOB (rh) */
#define RBA_REG_ERAY_OSID14_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID14_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID15_OID (rh) */
#define RBA_REG_ERAY_OSID15_OID_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OSID15_OID_LEN                                        RBA_REG_ERAY_UL(10)

/* RBA_REG_ERAY_OSID15_RXOA (rh) */
#define RBA_REG_ERAY_OSID15_RXOA_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_OSID15_RXOA_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OSID15_RXOB (rh) */
#define RBA_REG_ERAY_OSID15_RXOB_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OSID15_RXOB_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_NMV1_NM (rh) */
#define RBA_REG_ERAY_NMV1_NM_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NMV1_NM_LEN                                           RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_NMV2_NM (rh) */
#define RBA_REG_ERAY_NMV2_NM_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NMV2_NM_LEN                                           RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_NMV3_NM (rh) */
#define RBA_REG_ERAY_NMV3_NM_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_NMV3_NM_LEN                                           RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_MRC_FDB (rw) */
#define RBA_REG_ERAY_MRC_FDB_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MRC_FDB_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MRC_FFB (rw) */
#define RBA_REG_ERAY_MRC_FFB_POS                                           RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MRC_FFB_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MRC_LCB (rw) */
#define RBA_REG_ERAY_MRC_LCB_POS                                           RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MRC_LCB_LEN                                           RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MRC_SEC (rw) */
#define RBA_REG_ERAY_MRC_SEC_POS                                           RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MRC_SEC_LEN                                           RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_MRC_SPLM (rw) */
#define RBA_REG_ERAY_MRC_SPLM_POS                                          RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MRC_SPLM_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FRF_CH (rw) */
#define RBA_REG_ERAY_FRF_CH_POS                                            RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_FRF_CH_LEN                                            RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_FRF_FID (rw) */
#define RBA_REG_ERAY_FRF_FID_POS                                           RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_FRF_FID_LEN                                           RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_FRF_CYF (rw) */
#define RBA_REG_ERAY_FRF_CYF_POS                                           RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_FRF_CYF_LEN                                           RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_FRF_RSS (rw) */
#define RBA_REG_ERAY_FRF_RSS_POS                                           RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_FRF_RSS_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FRF_RNF (rw) */
#define RBA_REG_ERAY_FRF_RNF_POS                                           RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_FRF_RNF_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FRFM_MFID (rw) */
#define RBA_REG_ERAY_FRFM_MFID_POS                                         RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_FRFM_MFID_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_FCL_CL (rw) */
#define RBA_REG_ERAY_FCL_CL_POS                                            RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_FCL_CL_LEN                                            RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MHDS_EIBF (rwh) */
#define RBA_REG_ERAY_MHDS_EIBF_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MHDS_EIBF_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_EOBF (rwh) */
#define RBA_REG_ERAY_MHDS_EOBF_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MHDS_EOBF_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_EMR (rwh) */
#define RBA_REG_ERAY_MHDS_EMR_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MHDS_EMR_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_ETBF1 (rwh) */
#define RBA_REG_ERAY_MHDS_ETBF1_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MHDS_ETBF1_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_ETBF2 (rwh) */
#define RBA_REG_ERAY_MHDS_ETBF2_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MHDS_ETBF2_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_FMBD (rwh) */
#define RBA_REG_ERAY_MHDS_FMBD_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MHDS_FMBD_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_MFMB (rwh) */
#define RBA_REG_ERAY_MHDS_MFMB_POS                                         RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MHDS_MFMB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_CRAM (rh) */
#define RBA_REG_ERAY_MHDS_CRAM_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MHDS_CRAM_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDS_FMB (rh) */
#define RBA_REG_ERAY_MHDS_FMB_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MHDS_FMB_LEN                                          RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_MHDS_MBT (rh) */
#define RBA_REG_ERAY_MHDS_MBT_POS                                          RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MHDS_MBT_LEN                                          RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_MHDS_MBU (rh) */
#define RBA_REG_ERAY_MHDS_MBU_POS                                          RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MHDS_MBU_LEN                                          RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_LDTS_LDTA (rh) */
#define RBA_REG_ERAY_LDTS_LDTA_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_LDTS_LDTA_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_LDTS_LDTB (rh) */
#define RBA_REG_ERAY_LDTS_LDTB_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_LDTS_LDTB_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_FSR_RFNE (rh) */
#define RBA_REG_ERAY_FSR_RFNE_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_FSR_RFNE_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FSR_RFCL (rh) */
#define RBA_REG_ERAY_FSR_RFCL_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_FSR_RFCL_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FSR_RFO (rh) */
#define RBA_REG_ERAY_FSR_RFO_POS                                           RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_FSR_RFO_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_FSR_RFFL (rh) */
#define RBA_REG_ERAY_FSR_RFFL_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_FSR_RFFL_LEN                                          RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_MHDF_SNUA (rwh) */
#define RBA_REG_ERAY_MHDF_SNUA_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MHDF_SNUA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_SNUB (rwh) */
#define RBA_REG_ERAY_MHDF_SNUB_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MHDF_SNUB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_FNFA (rwh) */
#define RBA_REG_ERAY_MHDF_FNFA_POS                                         RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MHDF_FNFA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_FNFB (rwh) */
#define RBA_REG_ERAY_MHDF_FNFB_POS                                         RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MHDF_FNFB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_TBFA (rwh) */
#define RBA_REG_ERAY_MHDF_TBFA_POS                                         RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MHDF_TBFA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_TBFB (rwh) */
#define RBA_REG_ERAY_MHDF_TBFB_POS                                         RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MHDF_TBFB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_TNSA (rwh) */
#define RBA_REG_ERAY_MHDF_TNSA_POS                                         RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MHDF_TNSA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_TNSB (rwh) */
#define RBA_REG_ERAY_MHDF_TNSB_POS                                         RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MHDF_TNSB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MHDF_WAHP (rwh) */
#define RBA_REG_ERAY_MHDF_WAHP_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MHDF_WAHP_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_CREL_DAY (r) */
#define RBA_REG_ERAY_CREL_DAY_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_CREL_DAY_LEN                                          RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_CREL_MON (r) */
#define RBA_REG_ERAY_CREL_MON_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_CREL_MON_LEN                                          RBA_REG_ERAY_UL(8)

/* RBA_REG_ERAY_CREL_YEAR (r) */
#define RBA_REG_ERAY_CREL_YEAR_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_CREL_YEAR_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_CREL_SUBSTEP (r) */
#define RBA_REG_ERAY_CREL_SUBSTEP_POS                                      RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_CREL_SUBSTEP_LEN                                      RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_CREL_STEP (r) */
#define RBA_REG_ERAY_CREL_STEP_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_CREL_STEP_LEN                                         RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_CREL_REL (r) */
#define RBA_REG_ERAY_CREL_REL_POS                                          RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_CREL_REL_LEN                                          RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_ENDN_ETV (r) */
#define RBA_REG_ERAY_ENDN_ETV_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ENDN_ETV_LEN                                          RBA_REG_ERAY_UL(32)

/* RBA_REG_ERAY_WRHS1_FID (rw) */
#define RBA_REG_ERAY_WRHS1_FID_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRHS1_FID_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_WRHS1_CYC (rw) */
#define RBA_REG_ERAY_WRHS1_CYC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRHS1_CYC_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_WRHS1_CHA (rw) */
#define RBA_REG_ERAY_WRHS1_CHA_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_WRHS1_CHA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_CHB (rw) */
#define RBA_REG_ERAY_WRHS1_CHB_POS                                         RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_WRHS1_CHB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_CFG (rw) */
#define RBA_REG_ERAY_WRHS1_CFG_POS                                         RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_WRHS1_CFG_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_PPIT (rw) */
#define RBA_REG_ERAY_WRHS1_PPIT_POS                                        RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_WRHS1_PPIT_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_TXM (rw) */
#define RBA_REG_ERAY_WRHS1_TXM_POS                                         RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_WRHS1_TXM_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS1_MBI (rw) */
#define RBA_REG_ERAY_WRHS1_MBI_POS                                         RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_WRHS1_MBI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_WRHS2_CRC (rw) */
#define RBA_REG_ERAY_WRHS2_CRC_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRHS2_CRC_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_WRHS2_PLC (rw) */
#define RBA_REG_ERAY_WRHS2_PLC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_WRHS2_PLC_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_WRHS3_DP (rw) */
#define RBA_REG_ERAY_WRHS3_DP_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_WRHS3_DP_LEN                                          RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_IBCM_LHSH (rwh) */
#define RBA_REG_ERAY_IBCM_LHSH_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_IBCM_LHSH_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_LDSH (rwh) */
#define RBA_REG_ERAY_IBCM_LDSH_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_IBCM_LDSH_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_STXRH (rwh) */
#define RBA_REG_ERAY_IBCM_STXRH_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_IBCM_STXRH_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_LHSS (rh) */
#define RBA_REG_ERAY_IBCM_LHSS_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_IBCM_LHSS_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_LDSS (rh) */
#define RBA_REG_ERAY_IBCM_LDSS_POS                                         RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_IBCM_LDSS_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCM_STXRS (rh) */
#define RBA_REG_ERAY_IBCM_STXRS_POS                                        RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_IBCM_STXRS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCR_IBRH (rwh) */
#define RBA_REG_ERAY_IBCR_IBRH_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_IBCR_IBRH_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_IBCR_IBSYH (rh) */
#define RBA_REG_ERAY_IBCR_IBSYH_POS                                        RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_IBCR_IBSYH_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_IBCR_IBRS (rh) */
#define RBA_REG_ERAY_IBCR_IBRS_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_IBCR_IBRS_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_IBCR_IBSYS (rh) */
#define RBA_REG_ERAY_IBCR_IBSYS_POS                                        RBA_REG_ERAY_UL(31)
#define RBA_REG_ERAY_IBCR_IBSYS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_FID (rh) */
#define RBA_REG_ERAY_RDHS1_FID_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDHS1_FID_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_RDHS1_CYC (rh) */
#define RBA_REG_ERAY_RDHS1_CYC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDHS1_CYC_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_RDHS1_CHA (rh) */
#define RBA_REG_ERAY_RDHS1_CHA_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDHS1_CHA_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_CHB (rh) */
#define RBA_REG_ERAY_RDHS1_CHB_POS                                         RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_RDHS1_CHB_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_CFG (rh) */
#define RBA_REG_ERAY_RDHS1_CFG_POS                                         RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_RDHS1_CFG_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_PPIT (rh) */
#define RBA_REG_ERAY_RDHS1_PPIT_POS                                        RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_RDHS1_PPIT_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_TXM (rh) */
#define RBA_REG_ERAY_RDHS1_TXM_POS                                         RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_RDHS1_TXM_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS1_MBI (rh) */
#define RBA_REG_ERAY_RDHS1_MBI_POS                                         RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_RDHS1_MBI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS2_CRC (rh) */
#define RBA_REG_ERAY_RDHS2_CRC_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDHS2_CRC_LEN                                         RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_RDHS2_PLC (rh) */
#define RBA_REG_ERAY_RDHS2_PLC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDHS2_PLC_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_RDHS2_PLR (rh) */
#define RBA_REG_ERAY_RDHS2_PLR_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDHS2_PLR_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_RDHS3_DP (rh) */
#define RBA_REG_ERAY_RDHS3_DP_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_RDHS3_DP_LEN                                          RBA_REG_ERAY_UL(11)

/* RBA_REG_ERAY_RDHS3_RCC (rh) */
#define RBA_REG_ERAY_RDHS3_RCC_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_RDHS3_RCC_LEN                                         RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_RDHS3_RCI (rh) */
#define RBA_REG_ERAY_RDHS3_RCI_POS                                         RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_RDHS3_RCI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS3_SFI (rh) */
#define RBA_REG_ERAY_RDHS3_SFI_POS                                         RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_RDHS3_SFI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS3_SYN (rh) */
#define RBA_REG_ERAY_RDHS3_SYN_POS                                         RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_RDHS3_SYN_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS3_NFI (rh) */
#define RBA_REG_ERAY_RDHS3_NFI_POS                                         RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_RDHS3_NFI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_RDHS3_PPI (rh) */
#define RBA_REG_ERAY_RDHS3_PPI_POS                                         RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_RDHS3_PPI_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_VFRA (rh) */
#define RBA_REG_ERAY_MBS_VFRA_POS                                          RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_MBS_VFRA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_VFRB (rh) */
#define RBA_REG_ERAY_MBS_VFRB_POS                                          RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_MBS_VFRB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SEOA (rh) */
#define RBA_REG_ERAY_MBS_SEOA_POS                                          RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_MBS_SEOA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SEOB (rh) */
#define RBA_REG_ERAY_MBS_SEOB_POS                                          RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_MBS_SEOB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_CEOA (rh) */
#define RBA_REG_ERAY_MBS_CEOA_POS                                          RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_MBS_CEOA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_CEOB (rh) */
#define RBA_REG_ERAY_MBS_CEOB_POS                                          RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_MBS_CEOB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SVOA (rh) */
#define RBA_REG_ERAY_MBS_SVOA_POS                                          RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_MBS_SVOA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SVOB (rh) */
#define RBA_REG_ERAY_MBS_SVOB_POS                                          RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_MBS_SVOB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_TCIA (rh) */
#define RBA_REG_ERAY_MBS_TCIA_POS                                          RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_MBS_TCIA_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_TCIB (rh) */
#define RBA_REG_ERAY_MBS_TCIB_POS                                          RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_MBS_TCIB_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_ESA (rh) */
#define RBA_REG_ERAY_MBS_ESA_POS                                           RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_MBS_ESA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_ESB (rh) */
#define RBA_REG_ERAY_MBS_ESB_POS                                           RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_MBS_ESB_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_MLST (rh) */
#define RBA_REG_ERAY_MBS_MLST_POS                                          RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_MBS_MLST_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_FTA (rh) */
#define RBA_REG_ERAY_MBS_FTA_POS                                           RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_MBS_FTA_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_FTB (rh) */
#define RBA_REG_ERAY_MBS_FTB_POS                                           RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_MBS_FTB_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_CCS (rh) */
#define RBA_REG_ERAY_MBS_CCS_POS                                           RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_MBS_CCS_LEN                                           RBA_REG_ERAY_UL(6)

/* RBA_REG_ERAY_MBS_RCIS (rh) */
#define RBA_REG_ERAY_MBS_RCIS_POS                                          RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_MBS_RCIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SFIS (rh) */
#define RBA_REG_ERAY_MBS_SFIS_POS                                          RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_MBS_SFIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_SYNS (rh) */
#define RBA_REG_ERAY_MBS_SYNS_POS                                          RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_MBS_SYNS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_NFIS (rh) */
#define RBA_REG_ERAY_MBS_NFIS_POS                                          RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_MBS_NFIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_PPIS (rh) */
#define RBA_REG_ERAY_MBS_PPIS_POS                                          RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_MBS_PPIS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_MBS_RESS (rh) */
#define RBA_REG_ERAY_MBS_RESS_POS                                          RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_MBS_RESS_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCM_RHSS (rwh) */
#define RBA_REG_ERAY_OBCM_RHSS_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OBCM_RHSS_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCM_RDSS (rwh) */
#define RBA_REG_ERAY_OBCM_RDSS_POS                                         RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_OBCM_RDSS_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCM_RHSH (rh) */
#define RBA_REG_ERAY_OBCM_RHSH_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_OBCM_RHSH_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCM_RDSH (rh) */
#define RBA_REG_ERAY_OBCM_RDSH_POS                                         RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_OBCM_RDSH_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCR_OBRS (rw) */
#define RBA_REG_ERAY_OBCR_OBRS_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OBCR_OBRS_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_OBCR_VIEW (rw) */
#define RBA_REG_ERAY_OBCR_VIEW_POS                                         RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_OBCR_VIEW_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCR_REQ (rw) */
#define RBA_REG_ERAY_OBCR_REQ_POS                                          RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_OBCR_REQ_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCR_OBSYS (rh) */
#define RBA_REG_ERAY_OBCR_OBSYS_POS                                        RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_OBCR_OBSYS_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OBCR_OBRH (rh) */
#define RBA_REG_ERAY_OBCR_OBRH_POS                                         RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_OBCR_OBRH_LEN                                         RBA_REG_ERAY_UL(7)

/* RBA_REG_ERAY_OTSS_OTGB0 (rw) */
#define RBA_REG_ERAY_OTSS_OTGB0_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OTSS_OTGB0_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_OTSS_OTGB1 (rw) */
#define RBA_REG_ERAY_OTSS_OTGB1_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_OTSS_OTGB1_LEN                                        RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_OTSS_OTGB2 (rw) */
#define RBA_REG_ERAY_OTSS_OTGB2_POS                                        RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_OTSS_OTGB2_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OCS_TGS (rw) */
#define RBA_REG_ERAY_OCS_TGS_POS                                           RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_OCS_TGS_LEN                                           RBA_REG_ERAY_UL(2)

/* RBA_REG_ERAY_OCS_TGB (rw) */
#define RBA_REG_ERAY_OCS_TGB_POS                                           RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_OCS_TGB_LEN                                           RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OCS_TG_P (w) */
#define RBA_REG_ERAY_OCS_TG_P_POS                                          RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_OCS_TG_P_LEN                                          RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OCS_SUS (rw) */
#define RBA_REG_ERAY_OCS_SUS_POS                                           RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_OCS_SUS_LEN                                           RBA_REG_ERAY_UL(4)

/* RBA_REG_ERAY_OCS_SUS_P (w) */
#define RBA_REG_ERAY_OCS_SUS_P_POS                                         RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_OCS_SUS_P_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_OCS_SUSSTA (rh) */
#define RBA_REG_ERAY_OCS_SUSSTA_POS                                        RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_OCS_SUSSTA_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_KRSTCLR_CLR (w) */
#define RBA_REG_ERAY_KRSTCLR_CLR_POS                                       RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_KRSTCLR_CLR_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_KRST1_RST (rwh) */
#define RBA_REG_ERAY_KRST1_RST_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_KRST1_RST_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_KRST0_RST (rwh) */
#define RBA_REG_ERAY_KRST0_RST_POS                                         RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_KRST0_RST_LEN                                         RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_KRST0_RSTSTAT (rw) */
#define RBA_REG_ERAY_KRST0_RSTSTAT_POS                                     RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_KRST0_RSTSTAT_LEN                                     RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN0 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN0_POS                                        RBA_REG_ERAY_UL(0)
#define RBA_REG_ERAY_ACCEN0_EN0_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN1 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN1_POS                                        RBA_REG_ERAY_UL(1)
#define RBA_REG_ERAY_ACCEN0_EN1_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN2 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN2_POS                                        RBA_REG_ERAY_UL(2)
#define RBA_REG_ERAY_ACCEN0_EN2_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN3 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN3_POS                                        RBA_REG_ERAY_UL(3)
#define RBA_REG_ERAY_ACCEN0_EN3_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN4 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN4_POS                                        RBA_REG_ERAY_UL(4)
#define RBA_REG_ERAY_ACCEN0_EN4_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN5 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN5_POS                                        RBA_REG_ERAY_UL(5)
#define RBA_REG_ERAY_ACCEN0_EN5_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN6 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN6_POS                                        RBA_REG_ERAY_UL(6)
#define RBA_REG_ERAY_ACCEN0_EN6_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN7 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN7_POS                                        RBA_REG_ERAY_UL(7)
#define RBA_REG_ERAY_ACCEN0_EN7_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN8 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN8_POS                                        RBA_REG_ERAY_UL(8)
#define RBA_REG_ERAY_ACCEN0_EN8_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN9 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN9_POS                                        RBA_REG_ERAY_UL(9)
#define RBA_REG_ERAY_ACCEN0_EN9_LEN                                        RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN10 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN10_POS                                       RBA_REG_ERAY_UL(10)
#define RBA_REG_ERAY_ACCEN0_EN10_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN11 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN11_POS                                       RBA_REG_ERAY_UL(11)
#define RBA_REG_ERAY_ACCEN0_EN11_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN12 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN12_POS                                       RBA_REG_ERAY_UL(12)
#define RBA_REG_ERAY_ACCEN0_EN12_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN13 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN13_POS                                       RBA_REG_ERAY_UL(13)
#define RBA_REG_ERAY_ACCEN0_EN13_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN14 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN14_POS                                       RBA_REG_ERAY_UL(14)
#define RBA_REG_ERAY_ACCEN0_EN14_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN15 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN15_POS                                       RBA_REG_ERAY_UL(15)
#define RBA_REG_ERAY_ACCEN0_EN15_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN16 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN16_POS                                       RBA_REG_ERAY_UL(16)
#define RBA_REG_ERAY_ACCEN0_EN16_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN17 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN17_POS                                       RBA_REG_ERAY_UL(17)
#define RBA_REG_ERAY_ACCEN0_EN17_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN18 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN18_POS                                       RBA_REG_ERAY_UL(18)
#define RBA_REG_ERAY_ACCEN0_EN18_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN19 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN19_POS                                       RBA_REG_ERAY_UL(19)
#define RBA_REG_ERAY_ACCEN0_EN19_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN20 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN20_POS                                       RBA_REG_ERAY_UL(20)
#define RBA_REG_ERAY_ACCEN0_EN20_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN21 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN21_POS                                       RBA_REG_ERAY_UL(21)
#define RBA_REG_ERAY_ACCEN0_EN21_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN22 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN22_POS                                       RBA_REG_ERAY_UL(22)
#define RBA_REG_ERAY_ACCEN0_EN22_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN23 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN23_POS                                       RBA_REG_ERAY_UL(23)
#define RBA_REG_ERAY_ACCEN0_EN23_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN24 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN24_POS                                       RBA_REG_ERAY_UL(24)
#define RBA_REG_ERAY_ACCEN0_EN24_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN25 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN25_POS                                       RBA_REG_ERAY_UL(25)
#define RBA_REG_ERAY_ACCEN0_EN25_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN26 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN26_POS                                       RBA_REG_ERAY_UL(26)
#define RBA_REG_ERAY_ACCEN0_EN26_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN27 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN27_POS                                       RBA_REG_ERAY_UL(27)
#define RBA_REG_ERAY_ACCEN0_EN27_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN28 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN28_POS                                       RBA_REG_ERAY_UL(28)
#define RBA_REG_ERAY_ACCEN0_EN28_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN29 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN29_POS                                       RBA_REG_ERAY_UL(29)
#define RBA_REG_ERAY_ACCEN0_EN29_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN30 (rw) */
#define RBA_REG_ERAY_ACCEN0_EN30_POS                                       RBA_REG_ERAY_UL(30)
#define RBA_REG_ERAY_ACCEN0_EN30_LEN                                       RBA_REG_ERAY_UL(1)

/* RBA_REG_ERAY_ACCEN0_EN31 (rw) */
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
