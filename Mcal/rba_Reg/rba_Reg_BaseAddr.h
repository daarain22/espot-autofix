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

#ifndef RBA_REG_BASEADDR_H
#define RBA_REG_BASEADDR_H

#include "Mcu_Cfg_Machine.h"
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* if this header is used in C-context, add type suffix to constant values */
/* in linker context, do not use suffixes                                  */

#ifdef LINK_RUN
  #define DEF_CONST(x) x
#else
  #define DEF_CONST(x) x##UL
#endif

#if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)
#ifdef LINK_RUN
/******************************************/
/*                                        */
/*  TC IFX_UC1_DEV3 register description  */
/*                                        */
/******************************************/
/*ADMA*/
ADMA       = 0xF8700900;

/*AGBT*/
AGBT       = 0xF00E1000;

/*AMU*/
AMU        = 0xF8700A00;
AMU0       = 0xF8700A00;
AMU1       = 0xF8700B00;

/*Asynchronous synchronous Interface */
ASCLIN     = 0xF0000600;
ASCLIN0    = 0xF0000600;
ASCLIN1    = 0xF0000700;
ASCLIN2    = 0xF0000800;
ASCLIN3    = 0xF0000900;

/*Bus Monitor Unit */
BMU        = 0xF0030800;

/* MultiCAN controller */
CAN        = 0xF0018000;

/* CBS */
CBS        = 0xF0000408;

/*Capture and Compare Unit*/
CCU6       = 0xF0002A00;
CCU60      = 0xF0002A00;
CCU61      = 0xF0002B00;
CCU62      = 0xF0002C00;
CCU63      = 0xF0002D00;

/*CIF */
CIF        = 0xF00E1F00;

/* Core registers */
CORE       = 0xF881F000;
CORE0      = 0xF881F000;
CORE1      = 0xF883F000;
CORE2      = 0xF885F000;

CPU        = 0xF881900C;
CPU0       = 0xF881900C;
CPU1       = 0xF883900C;
CPU2       = 0xF885900C;

/* core special function registers */
CSFR        = 0xF8818100;
CSFR0       = 0xF8818100;
CSFR1       = 0xF8838100;
CSFR2       = 0xF8858100;

/*Direct Memory Access Controller */
DMA        = 0xF0014000;

/*DMI */
DMI        = 0xF8811030;
DMI0       = 0xF8811030;
DMI1       = 0xF8839040;
DMI2       = 0xF8859040;

/*Delta Sigma Analog to digital Converter */
DSADC      = 0xF0024000;

/*EBCU */
EBCU       = 0xF00E0108;

/*EMEM */
EMEM       = 0xF90E6000;

/*Flexray Protocol Controller */
ERAY       = 0xF001C000;

/*Ethernet Controller */
ETH        = 0xF001D000;

/*Flexible CRC Engine */
FCE        = 0xF0003F00;

/*FLASH */
FLASH      = 0xF8002008;
FLASH0     = 0xF8002008;

/*FPU */
FPU        = 0xF881A000;
FPU0       = 0xF881A000;
FPU1       = 0xF883A000;
FPU2       = 0xF885A000;

/*GPR */
GPR        = 0xF881FF00;
GPR0       = 0xF881FF00;
GPR1       = 0xF883FF00;
GPR2       = 0xF885FF00;

/*General Purpose Timer */
GPT12      = 0xF0002E00;
GPT120     = 0xF0002E00;
GPT121     = 0xF0002F00;

/*Global Timer Module */
GTM        = 0xF0100000;

/*HSCT */
HSCT       = 0xF0090000;

/*High Speed Serial Link */
HSSL       = 0xF0080000;

/*Inter Integrated Circuit Bus Interface */
I2C0       = 0xF00C0000;
I2C        = 0xF00C0000;

/*Interrupt Router */
INT        = 0xF0037008;

/*Input Output Monitor */
IOM        = 0xF0035000;

/*Local memory Unit */
LMU        = 0xF8700800;

/*Memory Checker */
MCDS       = 0xF00E8000;

/*Memory Checker */
MCHK       = 0xF0004008;

/*MMU */
MMU        = 0xF8818004;
MMU0       = 0xF8818004;
MMU1       = 0xF8838004;
MMU2       = 0xF8858004;

/*MPR */
MPR        = 0xF881C000;
MPR0       = 0xF881C000;
MPR1       = 0xF883C000;
MPR2       = 0xF885C000;

/*Microsecond Bus Controller */
MSC        = 0xF0002600;
MSC0       = 0xF0002600;
MSC1       = 0xF0002700;

/*Memory Test Unit */
MTU        = 0xF0060008;

/*Overlay Control Unit */
OVC        = 0xF880FB00;
OVC0       = 0xF880FB00;
OVC1       = 0xF882FB00;
OVC2       = 0xF884FB00;

/*GPIO Ports*/
P00        = 0xF003A000;
P01        = 0xF003A100;
P02        = 0xF003A200;
P10        = 0xF003B000;
P11        = 0xF003B100;
P12        = 0xF003B200;
P13        = 0xF003B300;
P14        = 0xF003B400;
P15        = 0xF003B500;
P20        = 0xF003C000;
P21        = 0xF003C100;
P22        = 0xF003C200;
P23        = 0xF003C300;
P32        = 0xF003D200;
P33        = 0xF003D300;
P34        = 0xF003D400;
P40        = 0xF003E000;

/*PMI */
PMI        = 0xF8819200;
PMI0       = 0xF8819200;
PMI1       = 0xF8839200;
PMI2       = 0xF8859200;

/*Program Memory Unit */
PMU        = 0xF8000508;

/*Peripheral Sensor Interface */
PSI5       = 0xF0005000;

/* Queued Synchrounous Peripheral Interface*/
QSPI       = 0xF0001C00;
QSPI0      = 0xF0001C00;
QSPI1      = 0xF0001D00;
QSPI2      = 0xF0001E00;
QSPI3      = 0xF0001F00;
QSPI4      = 0xF0002000;

/*System Peripheral Bus Control Unit */
SBCU       = 0xF0030008;

/*System Control Unit */
SCU        = 0xF0036008;

/*SDMA */
SDMA       = 0xF0010000;

/*Single Edge Nibble Transmission */
SENT       = 0xF0003000;

/*Safety Management Unit */
SMU        = 0xF0036808;

/* CPU Safety protection registers */

SPROT      = 0xF880E000;
SPROT0     = 0xF880E000;
SPROT1     = 0xF882E000;
SPROT2     = 0xF884E000;

/*SRC */
SRC        = 0xF0038000;

/* system timer */
STM        = 0xF0000000;
STM0       = 0xF0000000;
STM1       = 0xF0000100;
STM2       = 0xF0000200;

/*Analog-to-Digital Converter */
VADC       = 0xF0020000;

/*Shared Resource Interconnection Crossbar */
XBAR       = 0xF8700004;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV2_B)
#ifdef LINK_RUN
/******************************************/
/*                                        */
/*  TC IFX_UC1_DEV2_B register description*/
/*                                        */
/******************************************/

/*AMU*/
AMU        = 0xF8700A00;
AMU0       = 0xF8700A00;
AMU1       = 0xF8700B00;

/*Asynchronous synchronous Interface */
ASCLIN     = 0xF0000600;
ASCLIN0    = 0xF0000600;
ASCLIN1    = 0xF0000700;
ASCLIN2    = 0xF0000800;
ASCLIN3    = 0xF0000900;

/* MultiCAN controller */
CAN        = 0xF0018000;

/* CBS */
CBS        = 0xF0000408;

/*Capture and Compare Unit*/
CCU6       = 0xF0002A00;
CCU60      = 0xF0002A00;
CCU61      = 0xF0002B00;

/* CIF */
CIFBBB     = 0xF00E1F00;
CIF        = 0xF90E2000;
CIFISP     = 0xF90E2400;
CIFMI      = 0xF90E3400;
CIFJPE     = 0xF90E3800;
CIFISPIS   = 0xF90E4300;
CIFWD      = 0xF90E4400;
CIFLDS     = 0xF00E4500;
CIFDP      = 0xF00E4700;
CIFEP      = 0xF00E4900;
CIFMIEP    = 0xF00E5400;

/* Core registers */
CORE       = 0xF881F000;
CORE0      = 0xF881F000;
CORE1      = 0xF883F000;

CPU        = 0xF881900C;
CPU0       = 0xF881900C;
CPU1       = 0xF883900C;

/* core special function registers */
CSFR        = 0xF8818100;
CSFR0       = 0xF8818100;
CSFR1       = 0xF8838100;

/*Direct Memory Access Controller */
DMA        = 0xF0010000;

/*DMI */
DMI        = 0xF8811030;
DMI0       = 0xF8811030;
DMI1       = 0xF8831030;

/*Delta Sigma Analog to digital Converter */
DSADC      = 0xF0024000;

/*EMEM */
EMEM       = 0xF90E6000;

/*Flexray Protocol Controller */
ERAY       = 0xF001C000;
ERAY0      = 0xF001C000;

/*Ethernet Controller */
ETH        = 0xF001D000;

/*Flexible CRC Engine */
FCE        = 0xF0003F00;

/*FFT */
FFT        = 0xF8700C00;

/*FLASH */
FLASH      = 0xF8001000;
FLASH0     = 0xF8001000;

/*FPU */
FPU        = 0xF881A000;
FPU0       = 0xF881A000;
FPU1       = 0xF883A000;

/*GPR */
GPR        = 0xF881FF00;
GPR0       = 0xF881FF00;
GPR1       = 0xF883FF00;

/*General Purpose Timer */
GPT12      = 0xF0002E00;
GPT120     = 0xF0002E00;

/*Global Timer Module */
GTM        = 0xF0100000;

/*HSCT */
HSCT       = 0xF0090000;

/*High Speed Serial Link */
HSSL       = 0xF0080000;

/*Inter Integrated Circuit Bus Interface */
I2C        = 0xF00C0000;
I2C0       = 0xF00C0000;

/*Interrupt Router */
INT        = 0xF0037008;

/*Input Output Monitor */
IOM        = 0xF0035000;

/*Local memory Unit */
LMU        = 0xF8700800;

/*MMU */
MMU        = 0xF8818004;
MMU0       = 0xF8818004;
MMU1       = 0xF8838004;

/*MPR */
MPR        = 0xF881C000;
MPR0       = 0xF881C000;
MPR1       = 0xF883C000;

/*Microsecond Bus Controller */
MSC        = 0xF0002600;
MSC0       = 0xF0002600;
MSC1       = 0xF0002700;

/*Memory Test Unit */
MTU        = 0xF0060000;

/*Overlay Control Unit */
OVC        = 0xF880FB00;
OVC0       = 0xF880FB00;
OVC1       = 0xF882FB00;

/*GPIO Ports*/
P00        = 0xF003A000;
P02        = 0xF003A200;
P10        = 0xF003B000;
P11        = 0xF003B100;
P13        = 0xF003B300;
P14        = 0xF003B400;
P15        = 0xF003B500;
P20        = 0xF003C000;
P21        = 0xF003C100;
P22        = 0xF003C200;
P23        = 0xF003C300;
P32        = 0xF003D200;
P33        = 0xF003D300;
P40        = 0xF003E000;

/*PMI */
PMI        = 0xF8819200;
PMI0       = 0xF8819200;
PMI1       = 0xF8839200;

/*Program Memory Unit */
PMU        = 0xF8000508;

/*Peripheral Sensor Interface */
PSI5       = 0xF0005000;

/*Peripheral Sensor Interface-s */
PSI5S      = 0xF0007000;

/* Queued Synchrounous Peripheral Interface*/
QSPI       = 0xF0001C00;
QSPI0      = 0xF0001C00;
QSPI1      = 0xF0001D00;
QSPI2      = 0xF0001E00;
QSPI3      = 0xF0001F00;

/*System Peripheral Bus Control Unit */
SBCU       = 0xF0030008;

/*System Control Unit */
SCU        = 0xF0036008;

/*Single Edge Nibble Transmission */
SENT       = 0xF0003000;

/*Safety Management Unit */
SMU        = 0xF0036800;

/* CPU Safety protection registers */

SPROT      = 0xF880E000;
SPROT0     = 0xF880E000;
SPROT1     = 0xF882E000;

/*SRC */
SRC        = 0xF0038000;

/* system timer */
STM        = 0xF0000000;
STM0       = 0xF0000000;
STM1       = 0xF0000100;

/*Analog-to-Digital Converter */
VADC       = 0xF0020000;

/*Shared Resource Interconnection Crossbar */
XBAR       = 0xF8700000;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_B)
#ifdef LINK_RUN
/******************************************/
/*                                        */
/*  TC IFX_UC1_DEV3_B register description  */
/*                                        */
/******************************************/

/*ADMA*/
ADMA       = 0xF8700900;

/*AGBT*/
AGBT       = 0xF00E1000;

/*AMU*/
AMU        = 0xF8700A00;
AMU0       = 0xF8700A00;
AMU1       = 0xF8700B00;

/*Asynchronous synchronous Interface */
ASCLIN     = 0xF0000600;
ASCLIN0    = 0xF0000600;
ASCLIN1    = 0xF0000700;
ASCLIN2    = 0xF0000800;
ASCLIN3    = 0xF0000900;

/* MultiCAN controller */
CAN        = 0xF0018000;

/* CBS */
CBS        = 0xF0000408;

/*Capture and Compare Unit*/
CCU6       = 0xF0002A00;
CCU60      = 0xF0002A00;
CCU61      = 0xF0002B00;

/* Core registers */
CORE       = 0xF881F000;
CORE0      = 0xF881F000;
CORE1      = 0xF883F000;
CORE2      = 0xF885F000;

CPU        = 0xF881900C;
CPU0       = 0xF881900C;
CPU1       = 0xF883900C;
CPU2       = 0xF885900C;

/* core special function registers */
CSFR        = 0xF8818100;
CSFR0       = 0xF8818100;
CSFR1       = 0xF8838100;
CSFR2       = 0xF8858100;

/*Direct Memory Access Controller */
DMA        = 0xF0010000;

/*DMI */
DMI        = 0xF8811030;
DMI0       = 0xF8811030;
DMI1       = 0xF8839040;
DMI2       = 0xF8859040;

/*Delta Sigma Analog to digital Converter */
DSADC      = 0xF0024000;

/*EBCU */
EBCU       = 0xF00E0108;

/*EMEM */
EMEM       = 0xF90E6000;

/*Flexray Protocol Controller */
ERAY       = 0xF001C000;

/*Ethernet Controller */
ETH        = 0xF001D000;

/*Flexible CRC Engine */
FCE        = 0xF0003F00;

/*FLASH */
FLASH      = 0xF8001000;
FLASH0     = 0xF8001000;

/*FPU */
FPU        = 0xF881A000;
FPU0       = 0xF881A000;
FPU1       = 0xF883A000;
FPU2       = 0xF885A000;

/*GPR */
GPR        = 0xF881FF00;
GPR0       = 0xF881FF00;
GPR1       = 0xF883FF00;
GPR2       = 0xF885FF00;

/*General Purpose Timer */
GPT12      = 0xF0002E00;
GPT120     = 0xF0002E00;

/*Global Timer Module */
GTM        = 0xF0100000;

/*HSCT */
HSCT       = 0xF0090000;

/*High Speed Serial Link */
HSSL       = 0xF0080000;

/*Inter Integrated Circuit Bus Interface */
I2C0       = 0xF00C0000;
I2C        = 0xF00C0000;

/*Interrupt Router */
INT        = 0xF0037008;

/*Input Output Monitor */
IOM        = 0xF0035000;

/*Local memory Unit */
LMU        = 0xF8700800;

/*Memory Checker */
MCDS       = 0xF00E8000;

/*MMU */
MMU        = 0xF8818004;
MMU0       = 0xF8818004;
MMU1       = 0xF8838004;
MMU2       = 0xF8858004;

/*MPR */
MPR        = 0xF881C000;
MPR0       = 0xF881C000;
MPR1       = 0xF883C000;
MPR2       = 0xF885C000;

/*Microsecond Bus Controller */
MSC        = 0xF0002600;
MSC0       = 0xF0002600;
MSC1       = 0xF0002700;

/*Memory Test Unit */
MTU        = 0xF0060000;

/*Overlay Control Unit */
OVC        = 0xF880FB00;
OVC0       = 0xF880FB00;
OVC1       = 0xF882FB00;
OVC2       = 0xF884FB00;

/*GPIO Ports*/
P00        = 0xF003A000;
P01        = 0xF003A100;
P02        = 0xF003A200;
P10        = 0xF003B000;
P11        = 0xF003B100;
P12        = 0xF003B200;
P13        = 0xF003B300;
P14        = 0xF003B400;
P15        = 0xF003B500;
P20        = 0xF003C000;
P21        = 0xF003C100;
P22        = 0xF003C200;
P23        = 0xF003C300;
P32        = 0xF003D200;
P33        = 0xF003D300;
P34        = 0xF003D400;
P40        = 0xF003E000;

/*PMI */
PMI        = 0xF8819200;
PMI0       = 0xF8819200;
PMI1       = 0xF8839200;
PMI2       = 0xF8859200;

/*Program Memory Unit */
PMU        = 0xF8000508;

/*Peripheral Sensor Interface */
PSI5       = 0xF0005000;

/*Peripheral Sensor Interface-s */
PSI5S      = 0xF0007000;

/* Queued Synchrounous Peripheral Interface*/
QSPI       = 0xF0001C00;
QSPI0      = 0xF0001C00;
QSPI1      = 0xF0001D00;
QSPI2      = 0xF0001E00;
QSPI3      = 0xF0001F00;

/*System Peripheral Bus Control Unit */
SBCU       = 0xF0030008;

/*System Control Unit */
SCU        = 0xF0036008;

  /*Single Edge Nibble Transmission */
SENT       = 0xF0003000;

/*Safety Management Unit */
SMU        = 0xF0036800;

/* CPU Safety protection registers */

SPROT      = 0xF880E000;
SPROT0     = 0xF880E000;
SPROT1     = 0xF882E000;
SPROT2     = 0xF884E000;

/*SRC */
SRC        = 0xF0038000;

/* system timer */
STM        = 0xF0000000;
STM0       = 0xF0000000;
STM1       = 0xF0000100;
STM2       = 0xF0000200;

/*Analog-to-Digital Converter */
VADC       = 0xF0020000;

/*Shared Resource Interconnection Crossbar */
XBAR       = 0xF8700000;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_C)
#ifdef LINK_RUN
/******************************************/
/*                                        */
/*  TC IFX_UC1_DEV3_C register description  */
/*                                        */
/******************************************/

/*ADMA*/
ADMA       = 0xF8700900;

/*AGBT*/
AGBT       = 0xF00E1000;

/*AMU*/
AMU        = 0xF8700A00;
AMU0       = 0xF8700A00;
AMU1       = 0xF8700B00;

/*Asynchronous synchronous Interface */
ASCLIN     = 0xF0000600;
ASCLIN0    = 0xF0000600;
ASCLIN1    = 0xF0000700;
ASCLIN2    = 0xF0000800;
ASCLIN3    = 0xF0000900;

/* MultiCAN controller */
CAN        = 0xF0018000;

/* CBS */
CBS        = 0xF0000408;

/*Capture and Compare Unit*/
CCU6       = 0xF0002A00;
CCU60      = 0xF0002A00;
CCU61      = 0xF0002B00;

/* Core registers */
CORE       = 0xF881F000;
CORE0      = 0xF881F000;
CORE1      = 0xF883F000;
CORE2      = 0xF885F000;

CPU        = 0xF881900C;
CPU0       = 0xF881900C;
CPU1       = 0xF883900C;
CPU2       = 0xF885900C;

/* core special function registers */
CSFR        = 0xF8818100;
CSFR0       = 0xF8818100;
CSFR1       = 0xF8838100;
CSFR2       = 0xF8858100;

/*Direct Memory Access Controller */
DMA        = 0xF0010000;

/*DMI */
DMI        = 0xF8811030;
DMI0       = 0xF8811030;
DMI1       = 0xF8839040;
DMI2       = 0xF8859040;

/*Delta Sigma Analog to digital Converter */
DSADC      = 0xF0024000;

/*EBCU */
EBCU       = 0xF00E0108;

/*EMEM */
EMEM       = 0xF90E6000;

/*Flexray Protocol Controller */
ERAY       = 0xF001C000;

/*Ethernet Controller */
ETH        = 0xF001D000;

/*Flexible CRC Engine */
FCE        = 0xF0003F00;

/*FLASH */
FLASH      = 0xF8001000;
FLASH0     = 0xF8001000;

/*FPU */
FPU        = 0xF881A000;
FPU0       = 0xF881A000;
FPU1       = 0xF883A000;
FPU2       = 0xF885A000;

/*GPR */
GPR        = 0xF881FF00;
GPR0       = 0xF881FF00;
GPR1       = 0xF883FF00;
GPR2       = 0xF885FF00;

/*General Purpose Timer */
GPT12      = 0xF0002E00;
GPT120     = 0xF0002E00;

/*Global Timer Module */
GTM        = 0xF0100000;

/*HSCT */
HSCT       = 0xF0090000;

/*High Speed Serial Link */
HSSL       = 0xF0080000;

/*Inter Integrated Circuit Bus Interface */
I2C0       = 0xF00C0000;
I2C        = 0xF00C0000;

/*Interrupt Router */
INT        = 0xF0037008;

/*Input Output Monitor */
IOM        = 0xF0035000;

/*Local memory Unit */
LMU        = 0xF8700800;

/*Memory Checker */
MCDS       = 0xF00E8000;

/*MMU */
MMU        = 0xF8818004;
MMU0       = 0xF8818004;
MMU1       = 0xF8838004;
MMU2       = 0xF8858004;

/*MPR */
MPR        = 0xF881C000;
MPR0       = 0xF881C000;
MPR1       = 0xF883C000;
MPR2       = 0xF885C000;

/*Microsecond Bus Controller */
MSC        = 0xF0002600;
MSC0       = 0xF0002600;
MSC1       = 0xF0002700;

/*Memory Test Unit */
MTU        = 0xF0060000;

/*Overlay Control Unit */
OVC        = 0xF880FB00;
OVC0       = 0xF880FB00;
OVC1       = 0xF882FB00;
OVC2       = 0xF884FB00;

/*GPIO Ports*/
P00        = 0xF003A000;
P01        = 0xF003A100;
P02        = 0xF003A200;
P10        = 0xF003B000;
P11        = 0xF003B100;
P12        = 0xF003B200;
P13        = 0xF003B300;
P14        = 0xF003B400;
P15        = 0xF003B500;
P20        = 0xF003C000;
P21        = 0xF003C100;
P22        = 0xF003C200;
P23        = 0xF003C300;
P32        = 0xF003D200;
P33        = 0xF003D300;
P34        = 0xF003D400;
P40        = 0xF003E000;

/*PMI */
PMI        = 0xF8819200;
PMI0       = 0xF8819200;
PMI1       = 0xF8839200;
PMI2       = 0xF8859200;

/*Program Memory Unit */
PMU        = 0xF8000508;

/*Peripheral Sensor Interface */
PSI5       = 0xF0005000;

/*Peripheral Sensor Interface-s */
PSI5S      = 0xF0007000;

/* Queued Synchrounous Peripheral Interface*/
QSPI       = 0xF0001C00;
QSPI0      = 0xF0001C00;
QSPI1      = 0xF0001D00;
QSPI2      = 0xF0001E00;
QSPI3      = 0xF0001F00;

/*System Peripheral Bus Control Unit */
SBCU       = 0xF0030008;

/*System Control Unit */
SCU        = 0xF0036008;

  /*Single Edge Nibble Transmission */
SENT       = 0xF0003000;

/*Safety Management Unit */
SMU        = 0xF0036800;

/* CPU Safety protection registers */

SPROT      = 0xF880E000;
SPROT0     = 0xF880E000;
SPROT1     = 0xF882E000;
SPROT2     = 0xF884E000;

/*SRC */
SRC        = 0xF0038000;

/* system timer */
STM        = 0xF0000000;
STM0       = 0xF0000000;
STM1       = 0xF0000100;
STM2       = 0xF0000200;

/*Analog-to-Digital Converter */
VADC       = 0xF0020000;

/*Shared Resource Interconnection Crossbar */
XBAR       = 0xF8700000;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3_D)
#ifdef LINK_RUN
/*******************************************/
/*                                         */
/*  TC IFX_UC1_DEV3_D register description */
/*                                         */
/*******************************************/

/*ADMA*/
ADMA       = 0xF8700900;

/*AGBT*/
AGBT       = 0xF00E1000;

/*AMU*/
AMU        = 0xF8700A00;
AMU0       = 0xF8700A00;
AMU1       = 0xF8700B00;

/*Asynchronous synchronous Interface */
ASCLIN     = 0xF0000600;
ASCLIN0    = 0xF0000600;
ASCLIN1    = 0xF0000700;
ASCLIN2    = 0xF0000800;
ASCLIN3    = 0xF0000900;

/* MultiCAN controller */
CAN        = 0xF0018000;

/* CBS */
CBS        = 0xF0000408;

/*Capture and Compare Unit*/
CCU6       = 0xF0002A00;
CCU60      = 0xF0002A00;
CCU61      = 0xF0002B00;

/* Core registers */
CORE       = 0xF881F000;
CORE0      = 0xF881F000;
CORE1      = 0xF883F000;
CORE2      = 0xF885F000;

CPU        = 0xF881900C;
CPU0       = 0xF881900C;
CPU1       = 0xF883900C;
CPU2       = 0xF885900C;

/* core special function registers */
CSFR        = 0xF8818100;
CSFR0       = 0xF8818100;
CSFR1       = 0xF8838100;
CSFR2       = 0xF8858100;

/*Direct Memory Access Controller */
DMA        = 0xF0010000;

/*DMI */
DMI        = 0xF8811030;
DMI0       = 0xF8811030;
DMI1       = 0xF8839040;
DMI2       = 0xF8859040;

/*Delta Sigma Analog to digital Converter */
DSADC      = 0xF0024000;

/*EBCU */
EBCU       = 0xF00E0108;

/*EMEM */
EMEM       = 0xF90E6000;

/*Flexray Protocol Controller */
ERAY       = 0xF001C000;

/*Ethernet Controller */
ETH        = 0xF001D000;

/*Flexible CRC Engine */
FCE        = 0xF0003F00;

/*FLASH */
FLASH      = 0xF8001000;
FLASH0     = 0xF8001000;

/*FPU */
FPU        = 0xF881A000;
FPU0       = 0xF881A000;
FPU1       = 0xF883A000;
FPU2       = 0xF885A000;

/*GPR */
GPR        = 0xF881FF00;
GPR0       = 0xF881FF00;
GPR1       = 0xF883FF00;
GPR2       = 0xF885FF00;

/*General Purpose Timer */
GPT12      = 0xF0002E00;
GPT120     = 0xF0002E00;

/*Global Timer Module */
GTM        = 0xF0100000;

/*HSCT */
HSCT       = 0xF0090000;

/*High Speed Serial Link */
HSSL       = 0xF0080000;

/*Inter Integrated Circuit Bus Interface */
I2C0       = 0xF00C0000;
I2C        = 0xF00C0000;

/*Interrupt Router */
INT        = 0xF0037008;

/*Input Output Monitor */
IOM        = 0xF0035000;

/*Local memory Unit */
LMU        = 0xF8700800;

/*Memory Checker */
MCDS       = 0xF00E8000;

/*MMU */
MMU        = 0xF8818004;
MMU0       = 0xF8818004;
MMU1       = 0xF8838004;
MMU2       = 0xF8858004;

/*MPR */
MPR        = 0xF881C000;
MPR0       = 0xF881C000;
MPR1       = 0xF883C000;
MPR2       = 0xF885C000;

/*Microsecond Bus Controller */
MSC        = 0xF0002600;
MSC0       = 0xF0002600;
MSC1       = 0xF0002700;

/*Memory Test Unit */
MTU        = 0xF0060000;

/*Overlay Control Unit */
OVC        = 0xF880FB00;
OVC0       = 0xF880FB00;
OVC1       = 0xF882FB00;
OVC2       = 0xF884FB00;

/*GPIO Ports*/
P00        = 0xF003A000;
P01        = 0xF003A100;
P02        = 0xF003A200;
P10        = 0xF003B000;
P11        = 0xF003B100;
P12        = 0xF003B200;
P13        = 0xF003B300;
P14        = 0xF003B400;
P15        = 0xF003B500;
P20        = 0xF003C000;
P21        = 0xF003C100;
P22        = 0xF003C200;
P23        = 0xF003C300;
P32        = 0xF003D200;
P33        = 0xF003D300;
P34        = 0xF003D400;
P40        = 0xF003E000;

/*PMI */
PMI        = 0xF8819200;
PMI0       = 0xF8819200;
PMI1       = 0xF8839200;
PMI2       = 0xF8859200;

/*Program Memory Unit */
PMU        = 0xF8000508;

/*Peripheral Sensor Interface */
PSI5       = 0xF0005000;

/*Peripheral Sensor Interface-s */
PSI5S      = 0xF0007000;

/* Queued Synchrounous Peripheral Interface*/
QSPI       = 0xF0001C00;
QSPI0      = 0xF0001C00;
QSPI1      = 0xF0001D00;
QSPI2      = 0xF0001E00;
QSPI3      = 0xF0001F00;

/*System Peripheral Bus Control Unit */
SBCU       = 0xF0030008;

/*System Control Unit */
SCU        = 0xF0036008;

  /*Single Edge Nibble Transmission */
SENT       = 0xF0003000;

/*Safety Management Unit */
SMU        = 0xF0036800;

/* CPU Safety protection registers */

SPROT      = 0xF880E000;
SPROT0     = 0xF880E000;
SPROT1     = 0xF882E000;
SPROT2     = 0xF884E000;

/*SRC */
SRC        = 0xF0038000;

/* system timer */
STM        = 0xF0000000;
STM0       = 0xF0000000;
STM1       = 0xF0000100;
STM2       = 0xF0000200;

/*Analog-to-Digital Converter */
VADC       = 0xF0020000;

/*Shared Resource Interconnection Crossbar */
XBAR       = 0xF8700000;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4)
#ifdef LINK_RUN
/******************************************/
/*                                        */
/*  TC IFX_UC1_DEV4 register description  */
/*                                        */
/******************************************/

/*Asynchronous synchronous Interface */
ASCLIN     = 0xF0000600;
ASCLIN0    = 0xF0000600;
ASCLIN1    = 0xF0000700;
ASCLIN2    = 0xF0000800;
ASCLIN3    = 0xF0000900;

/* MultiCAN controller */
CAN        = 0xF0018000;
CANR       = 0xF0028000;

/* CBS */
CBS        = 0xF0000408;

/*Capture and Compare Unit*/
CCU6       = 0xF0002A00;
CCU60      = 0xF0002A00;
CCU61      = 0xF0002B00;

/* CIF */
CIF        = 0xF00E1F00;
CIFBBB     = 0xF00E1F00;
CIF        = 0xF00E2000;
CIFISP     = 0xF00E2400;
CIFMI      = 0xF00E3400;
CIFJPE     = 0xF00E3800;
CIFISPIS   = 0xF00E4300;
CIFWD      = 0xF00E4400;
CIFLDS     = 0xF00E4500;
CIFDP      = 0xF00E4700;
CIFEP      = 0xF00E4900;
CIFMIEP    = 0xF00E5400;

/* Core registers */
CORE       = 0xF881F000;
CORE0      = 0xF881F000;
CORE1      = 0xF883F000;
CORE2      = 0xF885F000;

CPU        = 0xF881900C;
CPU0       = 0xF881900C;
CPU1       = 0xF883900C;
CPU2       = 0xF885900C;

/* core special function registers */
CSFR        = 0xF8818100;
CSFR0       = 0xF8818100;
CSFR1       = 0xF8838100;
CSFR2       = 0xF8858100;

/*Direct Memory Access Controller */
DMA        = 0xF0010000;

/*DMI */
DMI        = 0xF8811030;
DMI0       = 0xF8811030;
DMI1       = 0xF8831030;
DMI2       = 0xF8851030;

/*Delta Sigma Analog to digital Converter */
DSADC      = 0xF0024000;

/*EBU */
EBU       = 0xF8000000;

/*EMEM */
EMEM       = 0xF90E6000;

/*Flexray Protocol Controller */
ERAY       = 0xF001C000;
ERAY0      = 0xF001C000;
ERAY1      = 0xF0017000;

/*Ethernet Controller */
ETH        = 0xF001D000;

/*Flexible CRC Engine */
FCE        = 0xF0003F00;

/*FFT */
FFT        = 0xF8700C00;

/*FLASH */
FLASH      = 0xF8001000;
FLASH0     = 0xF8001000;

/*FPU */
FPU        = 0xF881A000;
FPU0       = 0xF881A000;
FPU1       = 0xF883A000;
FPU2       = 0xF885A000;

/*GPR */
GPR        = 0xF881FF00;
GPR0       = 0xF881FF00;
GPR1       = 0xF883FF00;
GPR2       = 0xF885FF00;

/*General Purpose Timer */
GPT12      = 0xF0002E00;
GPT120     = 0xF0002E00;

/*Global Timer Module */
GTM        = 0xF0100000;

/*HSCT */
HSCT       = 0xF0090000;

/*High Speed Serial Link */
HSSL       = 0xF0080000;

/*Inter Integrated Circuit Bus Interface */
I2C        = 0xF00C0000;
I2C0       = 0xF00C0000;
I2C1       = 0xF00E0000;

/*Interrupt Router */
INT        = 0xF0037008;

/*Input Output Monitor */
IOM        = 0xF0035000;

/*Local memory Unit */
LMU        = 0xF8700800;

/*Memory Checker */
MCDS       = 0xF9100000;

/*MMU */
MMU        = 0xF8818004;
MMU0       = 0xF8818004;
MMU1       = 0xF8838004;
MMU2       = 0xF8858004;

/*MPR */
MPR        = 0xF881C000;
MPR0       = 0xF881C000;
MPR1       = 0xF883C000;
MPR2       = 0xF885C000;

/*Microsecond Bus Controller */
MSC        = 0xF0002600;
MSC0       = 0xF0002600;
MSC1       = 0xF0002700;
MSC2       = 0xF0002800;

/*Memory Test Unit */
MTU        = 0xF0060000;

/*Overlay Control Unit */
OVC        = 0xF880FB00;
OVC0       = 0xF880FB00;
OVC1       = 0xF882FB00;
OVC2       = 0xF884FB00;

/*GPIO Ports*/
P00        = 0xF003A000;
P01        = 0xF003A100;
P02        = 0xF003A200;
P10        = 0xF003B000;
P11        = 0xF003B100;
P12        = 0xF003B200;
P13        = 0xF003B300;
P14        = 0xF003B400;
P15        = 0xF003B500;
P20        = 0xF003C000;
P21        = 0xF003C100;
P22        = 0xF003C200;
P23        = 0xF003C300;
P24        = 0xF003C400;
P25        = 0xF003C500;
P26        = 0xF003C600;
P30        = 0xF003D000;
P31        = 0xF003D100;
P32        = 0xF003D200;
P33        = 0xF003D300;
P34        = 0xF003D400;
P40        = 0xF003E000;

/*PMI */
PMI        = 0xF8819200;
PMI0       = 0xF8819200;
PMI1       = 0xF8839200;
PMI2       = 0xF8859200;

/*Program Memory Unit */
PMU        = 0xF8000508;

/*Peripheral Sensor Interface */
PSI5       = 0xF0005000;

/*Peripheral Sensor Interface-s */
PSI5S      = 0xF0007000;

/* Queued Synchrounous Peripheral Interface*/
QSPI       = 0xF0001C00;
QSPI0      = 0xF0001C00;
QSPI1      = 0xF0001D00;
QSPI2      = 0xF0001E00;
QSPI3      = 0xF0001F00;
QSPI4      = 0xF0002000;
QSPI5      = 0xF0002100;

/*System Peripheral Bus Control Unit */
SBCU       = 0xF0030008;

/*System Control Unit */
SCU        = 0xF0036008;

/*Single Edge Nibble Transmission */
SENT       = 0xF0003000;

/*Safety Management Unit */
SMU        = 0xF0036800;

/* CPU Safety protection registers */

SPROT      = 0xF880E000;
SPROT0     = 0xF880E000;
SPROT1     = 0xF882E000;
SPROT2     = 0xF884E000;

/*SRC */
SRC        = 0xF0038000;

/* system timer */
STM        = 0xF0000000;
STM0       = 0xF0000000;
STM1       = 0xF0000100;
STM2       = 0xF0000200;

/*Analog-to-Digital Converter */
VADC       = 0xF0020000;

/*Shared Resource Interconnection Crossbar */
XBAR       = 0xF8700000;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4_B)
#ifdef LINK_RUN
/******************************************/
/*                                        */
/*  TC IFX_UC1_DEV4_B register description*/
/*                                        */
/******************************************/

/*AMU*/
AMU        = 0xF8700A00;
AMU0       = 0xF8700A00;
AMU1       = 0xF8700B00;

/*ADMA*/
ADMA       = 0xF8700900;

/*Asynchronous synchronous Interface */
ASCLIN     = 0xF0000600;
ASCLIN0    = 0xF0000600;
ASCLIN1    = 0xF0000700;
ASCLIN2    = 0xF0000800;
ASCLIN3    = 0xF0000900;

/* MultiCAN controller */
CAN        = 0xF0018000;
CANR       = 0xF0028000;

/* CBS */
CBS        = 0xF0000408;

/*Capture and Compare Unit*/
CCU6       = 0xF0002A00;
CCU60      = 0xF0002A00;
CCU61      = 0xF0002B00;

/* CIF */
CIF        = 0xF00E1F00;
CIFBBB     = 0xF00E1F00;
CIF        = 0xF00E2000;
CIFISP     = 0xF00E2400;
CIFMI      = 0xF00E3400;
CIFJPE     = 0xF00E3800;
CIFISPIS   = 0xF00E4300;
CIFWD      = 0xF00E4400;
CIFLDS     = 0xF00E4500;
CIFDP      = 0xF00E4700;
CIFEP      = 0xF00E4900;
CIFMIEP    = 0xF00E5400;

/* Core registers */
CORE       = 0xF881F000;
CORE0      = 0xF881F000;
CORE1      = 0xF883F000;
CORE2      = 0xF885F000;

CPU        = 0xF881900C;
CPU0       = 0xF881900C;
CPU1       = 0xF883900C;
CPU2       = 0xF885900C;

/* core special function registers */
CSFR        = 0xF8818100;
CSFR0       = 0xF8818100;
CSFR1       = 0xF8838100;
CSFR2       = 0xF8858100;

/*Direct Memory Access Controller */
DMA        = 0xF0010000;

/*DMI */
DMI        = 0xF8811030;
DMI0       = 0xF8811030;
DMI1       = 0xF8831030;
DMI2       = 0xF8851030;

/*Delta Sigma Analog to digital Converter */
DSADC      = 0xF0024000;

/*EBU */
EBU       = 0xF8000000;

/*EMEM */
EMEM       = 0xF90E6000;

/*Flexray Protocol Controller */
ERAY       = 0xF001C000;
ERAY0      = 0xF001C000;
ERAY1      = 0xF0017000;

/*Ethernet Controller */
ETH        = 0xF001D000;

/*Flexible CRC Engine */
FCE        = 0xF0003F00;

/*FFT */
FFT        = 0xF8700C00;

/*FLASH */
FLASH      = 0xF8001000;
FLASH0     = 0xF8001000;

/*FPU */
FPU        = 0xF881A000;
FPU0       = 0xF881A000;
FPU1       = 0xF883A000;
FPU2       = 0xF885A000;

/*GPR */
GPR        = 0xF881FF00;
GPR0       = 0xF881FF00;
GPR1       = 0xF883FF00;
GPR2       = 0xF885FF00;

/*General Purpose Timer */
GPT12      = 0xF0002E00;
GPT120     = 0xF0002E00;

/*Global Timer Module */
GTM        = 0xF0100000;

/*HSCT */
HSCT       = 0xF0090000;

/*High Speed Serial Link */
HSSL       = 0xF0080000;

/*Inter Integrated Circuit Bus Interface */
I2C        = 0xF00C0000;
I2C0       = 0xF00C0000;
I2C1       = 0xF00E0000;

/*Interrupt Router */
INT        = 0xF0037008;

/*Input Output Monitor */
IOM        = 0xF0035000;

/*Local memory Unit */
LMU        = 0xF8700800;

/*Memory Checker */
MCDS       = 0xF9100000;

/*MMU */
MMU        = 0xF8818004;
MMU0       = 0xF8818004;
MMU1       = 0xF8838004;
MMU2       = 0xF8858004;

/*MPR */
MPR        = 0xF881C000;
MPR0       = 0xF881C000;
MPR1       = 0xF883C000;
MPR2       = 0xF885C000;

/*Microsecond Bus Controller */
MSC        = 0xF0002600;
MSC0       = 0xF0002600;
MSC1       = 0xF0002700;
MSC2       = 0xF0002800;

/*Memory Test Unit */
MTU        = 0xF0060000;

/*Overlay Control Unit */
OVC        = 0xF880FB00;
OVC0       = 0xF880FB00;
OVC1       = 0xF882FB00;
OVC2       = 0xF884FB00;

/*GPIO Ports*/
P00        = 0xF003A000;
P01        = 0xF003A100;
P02        = 0xF003A200;
P10        = 0xF003B000;
P11        = 0xF003B100;
P12        = 0xF003B200;
P13        = 0xF003B300;
P14        = 0xF003B400;
P15        = 0xF003B500;
P20        = 0xF003C000;
P21        = 0xF003C100;
P22        = 0xF003C200;
P23        = 0xF003C300;
P24        = 0xF003C400;
P25        = 0xF003C500;
P26        = 0xF003C600;
P30        = 0xF003D000;
P31        = 0xF003D100;
P32        = 0xF003D200;
P33        = 0xF003D300;
P34        = 0xF003D400;
P40        = 0xF003E000;

/*PMI */
PMI        = 0xF8819200;
PMI0       = 0xF8819200;
PMI1       = 0xF8839200;
PMI2       = 0xF8859200;

/*Program Memory Unit */
PMU        = 0xF8000508;

/*Peripheral Sensor Interface */
PSI5       = 0xF0005000;

/*Peripheral Sensor Interface-s */
PSI5S      = 0xF0007000;

/* Queued Synchrounous Peripheral Interface*/
QSPI       = 0xF0001C00;
QSPI0      = 0xF0001C00;
QSPI1      = 0xF0001D00;
QSPI2      = 0xF0001E00;
QSPI3      = 0xF0001F00;
QSPI4      = 0xF0002000;
QSPI5      = 0xF0002100;

/*System Peripheral Bus Control Unit */
SBCU       = 0xF0030008;

/*System Control Unit */
SCU        = 0xF0036008;

/*Single Edge Nibble Transmission */
SENT       = 0xF0003000;

/*Safety Management Unit */
SMU        = 0xF0036800;

/* CPU Safety protection registers */

SPROT      = 0xF880E000;
SPROT0     = 0xF880E000;
SPROT1     = 0xF882E000;
SPROT2     = 0xF884E000;

/*SRC */
SRC        = 0xF0038000;

/* system timer */
STM        = 0xF0000000;
STM0       = 0xF0000000;
STM1       = 0xF0000100;
STM2       = 0xF0000200;

/*Analog-to-Digital Converter */
VADC       = 0xF0020000;

/*Shared Resource Interconnection Crossbar */
XBAR       = 0xF8700000;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3)
#ifdef LINK_RUN

/*AMU*/
AMU               = 0xFC0D0000;
AMU0              = 0xFC0D0000;
AMU1              = 0xFC0D0080;

/*C3*/
C3                = 0xA3F80000;

/*CMU */
CMU_FXBAR         = 0xFBFB0200;
CMU_SXBAR         = 0xFBFB0240;
CMU_PBRIDGE       = 0xFBFB0280;
CMU_PER           = 0xFBFB02C0;
CMU_ADCSD         = 0xFBFB0300;
CMU_ADCSAR        = 0xFBFB0340;
CMU_SENT          = 0xFBFB0380;
CMU_PSI5_F189     = 0xFBFB03C0;
CMU_PSI5_1US      = 0xFBFB0440;
CMU_PLL           = 0xFFFB0200;
CMU_HSM           = 0xA3F8C000;

 /*CRC*/
CRC_0             = 0xFFF64000;
CRC_1             = 0xFBF64000;

/*DIGRF*/
DIGRF_0           = 0xFFFD8000;
DIGRF_1           = 0xFFFDC000;
DIGRF_BD          = 0x0C804000;

/*DMA*/
DMA               = 0xFC0A0000;
eDMA              = 0xFC0A0000;

/*DMAMUX*/
DMAMUX            = 0xFFF6C000;
DMAMUX_0          = 0xFFF6C000;
DMAMUX_1          = 0xFFF6C200;
DMAMUX_2          = 0xFFF6C400;
DMAMUX_3          = 0xFFF6C600;
DMAMUX_4          = 0xFFF6C800;
DMAMUX_5          = 0xFFF6CA00;

/*DSPI*/
DSPI_2            = 0xFBE70000;
DSPI_3            = 0xFBE74000;
DSPI_5            = 0xFBE78000;
DSPI_0            = 0xFFE70000;
DSPI_1            = 0xFFE74000;
DSPI_4            = 0xFFE78000;
DSPI_12           = 0xFFE88000;

/*DTS*/
DTS               = 0xFFF38000;

/*FCCU*/
FCCU              = 0xFBF58000;

/*FEC*/
FEC               = 0xFC0B0004;

/*FLASH*/
FLASH             = 0xFFFE0000;

/*FR*/
FR                = 0xFFE50000;

/*GTM*/
GTM               = 0xFFD00000;

/*HSBI*/
HSBI              = 0xA3F14000;

/*HSM2HOST*/
HSM2HOST          = 0xA3F88000;

/*HSM */
HSM               = 0xA3F84000;

/*I2C*/
I2C0              = 0xFFE68000;

/*IMA*/
IMA               = 0xFFF54000;

/*INTC*/
INTC              = 0xFC040000;
INTC_HSM          = 0xA3F48000;

/*JDC*/
JDC               = 0xFFF3C000;

/*JTAGM*/
JTAGM             = 0xFFF48000;

/*LINFLEXD*/
LINFLEXD_2        = 0xFBE8C000;
LINFLEXD_15       = 0xFBEA8000;
LINFLEXD_0        = 0xFFE8C000;
LINFLEXD_1        = 0xFFE90000;
LINFLEXD_14       = 0xFFEA8000;

/*MC_CGM*/
MC_CGM            = 0xFFFB0700;

/*MC_ME*/
MC_ME             = 0xFFFB8000;

/*MC_PCU*/
MC_PCU            = 0xFFFA0040;

/*MC_RGM*/
MC_RGM            = 0xFFFA8000;

/*MCAN*/
MCAN_1            = 0xFFEE4000;
MCAN_2            = 0xFFEE8000;
MCAN_3            = 0xFFEEC000;

/*MEMU*/
MEMU              = 0xFFF50000;

/*PASS*/
PASS              = 0xFFFF4000;

/*PBRIDGE*/
PBRIDGE_B         = 0xF8000000;
PBRIDGE_A         = 0xFC000000;

/*PFLASH*/
PFLASH            = 0xFC030000;

/*PMCDIG*/
PMCDIG            = 0xFFFA0400;

/*PIT*/
PIT0              = 0xFFF84000;
PIT1              = 0xFFF80000;
PIT_HSM           = 0xA3F18000;

/*PLLDIG*/
PLLDIG            = 0xFFFB0100;

/*PRAM*/
PRAM              = 0xFC020000;

/*PSI5*/
PSI5_1            = 0xFBE40000;
PSI5_0            = 0xFFE40000;

/*SARADC*/
SARADC_1          = 0xFBE04000;
SARADC_2          = 0xFBE08000;
SARADC_3          = 0xFBE0C000;
SARADC_6          = 0xFBE18000;
SARADC_7          = 0xFBE1C000;
SARADC_0          = 0xFFE00000;
SARADC_4          = 0xFFE10000;
SARADC_B          = 0xFFE3C000;

/*SDADC*/
SDADC_0           = 0xFFF0C000;
SDADC_1           = 0xFBF0C000;
SDADC_2           = 0xFFF10000;
SDADC_3           = 0xFBF10000;
SDADC_4           = 0xFFF14000;
SDADC_5           = 0xFBF14000;

/*SEMA42*/
SEMA42            = 0xFC03C000;

/*SIPI*/
SIPI              = 0xFFFD0000;

/*SIUL2*/
SIUL2_PD          = 0xFFFC0004;
SIUL2_BD          = 0x0C800004;

/*SMPU*/
SMPU0             = 0xFC010000;
SMPU1             = 0xFC014000;
SMPU_HSM          = 0xA3F10000;

/*SRX*/
SRX_0             = 0xFFE5C000;
SRX_1             = 0xFBE5C000;

/*SSCM*/
SSCM              = 0xFFFF8000;

/*STCU2*/
STCU2             = 0xFFF44000;

/*STM*/
STM_0             = 0xFC068000;
STM_1             = 0xFC06C000;
STM_2             = 0xFC070000;

/*SWT*/
SWT_0             = 0xFC050000;
SWT_1             = 0xFC054000;
SWT_2             = 0xFC058000;

/*TTCAN*/
TTCAN             = 0xFFEDC000;

/*WKPU */
WKPU              = 0xFFF98000;

/*XBAR*/
XBAR_0            = 0xFC004000;
XBAR_1            = 0xFC008000;
XBAR_BD           = 0x0C810000;

/*XOSC*/
XOSC              = 0xFFFB0080;
#endif

#elif  (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3_C2)
#ifdef LINK_RUN

/*AMU*/
AMU               = 0xFC0D0000;
AMU0              = 0xFC0D0000;
AMU1              = 0xFC0D0100;

/*CMU */
CMU_FXBAR         = 0xFBFB0200;
CMU_SXBAR         = 0xFBFB0240;
CMU_PBRIDGE       = 0xFBFB0280;
CMU_PER           = 0xFBFB02C0;
CMU_ADCSD         = 0xFBFB0300;
CMU_ADCSAR        = 0xFBFB0340;
CMU_SENT          = 0xFBFB0380;
CMU_PSI5_F189     = 0xFBFB03C0;
CMU_PSI5_F125     = 0xFBFB0400;
CMU_PSI5_1US      = 0xFBFB0440;
CMU_PLL           = 0xFFFB0200;

 /*CRC*/
CRC_0             = 0xFFF64000;
CRC_1             = 0xFBF64000;

/*DMA*/
DMA               = 0xFC0A0000;
eDMA              = 0xFC0A0000;

/*DMAMUX*/
DMAMUX            = 0xFFF6C000;
DMAMUX_0          = 0xFFF6C000;
DMAMUX_1          = 0xFFF6C200;
DMAMUX_2          = 0xFFF6C400;
DMAMUX_3          = 0xFFF6C600;
DMAMUX_4          = 0xFFF6C800;
DMAMUX_5          = 0xFFF6CA00;

/*DSPI*/
DSPI_2            = 0xFBE70000;
DSPI_3            = 0xFBE74000;
DSPI_5            = 0xFBE78000;
DSPI_0            = 0xFFE70000;
DSPI_1            = 0xFFE74000;
DSPI_4            = 0xFFE78000;
DSPI_12           = 0xFFE88000;

/*DTS*/
DTS               = 0xFFF38000;

/*FCCU*/
FCCU              = 0xFBF58000;

/*FEC*/
FEC               = 0xFC0B0004;

/*FLASH*/
FLASH             = 0xFFFE0000;

/*FR*/
FR                = 0xFFE50000;

/*GTM*/
GTM               = 0xFFD00000;

/*I2C*/
I2C0              = 0xFFE68000;

/*IMA*/
IMA               = 0xFFF54000;

/*INTC*/
INTC              = 0xFC040000;

/*IRCOSC*/
IRCOSC            = 0xFFFB0000;

/*JDC*/
JDC               = 0xFFF3C000;

/*JTAGM*/
JTAGM             = 0xFFF48000;

/*LFAST*/
LFAST_0           = 0xFFFD8000;
LFAST_1           = 0xFFFDC000;

/*LINFLEXD*/
LINFLEXD_2        = 0xFBE8C000;
LINFLEXD_15       = 0xFBEA8000;
LINFLEXD_0        = 0xFFE8C000;
LINFLEXD_1        = 0xFFE90000;
LINFLEXD_14       = 0xFFEA8000;

/*MC_CGM*/
MC_CGM            = 0xFFFB0680;

/*MC_ME*/
MC_ME             = 0xFFFB8000;

/*MC_PCU*/
MC_PCU            = 0xFFFA0040;

/*MC_RGM*/
MC_RGM            = 0xFFFA8000;

/*MCAN*/
MCAN_1            = 0xFFEE4000;
MCAN_2            = 0xFFEE8000;
MCAN_3            = 0xFFEEC000;

/*MEMU*/
MEMU              = 0xFFF50000;

/*PASS*/
PASS              = 0xFFFF4000;

/*PBRIDGE*/
PBRIDGE_B         = 0xF8000000;
PBRIDGE_A         = 0xFC000000;

/*PCM*/
PCM               = 0xFC028000;

/*PFLASH*/
PFLASH            = 0xFC030000;

/*PMCDIG*/
PMCDIG            = 0xFFFA0400;

/*PIT*/
PIT0              = 0xFFF84000;
PIT1              = 0xFFF80000;

/*PLLDIG*/
PLLDIG            = 0xFFFB0100;

/*PRAM*/
PRAM              = 0xFC020000;

/*PSI5*/
PSI5_1            = 0xFBE40000;
PSI5_0            = 0xFFE40000;

/*PSI5S*/
PSI5S             = 0xFBF74000;

/*REG_PROT*/
REG_PROT          = 0x3800;

/*SARADC*/
SARADC_1          = 0xFBE04000;
SARADC_2          = 0xFBE08000;
SARADC_3          = 0xFBE0C000;
SARADC_6          = 0xFBE18000;
SARADC_7          = 0xFBE1C000;
SARADC_0          = 0xFFE00000;
SARADC_4          = 0xFFE10000;
SARADC_B          = 0xFFE3C000;

/*SDADC*/
SDADC_0           = 0xFFF0C000;
SDADC_1           = 0xFBF0C000;
SDADC_2           = 0xFFF10000;
SDADC_3           = 0xFBF10000;
SDADC_4           = 0xFFF14000;
SDADC_5           = 0xFBF14000;

/*SEMA42*/
SEMA42            = 0xFC03C000;

/*SIPI*/
SIPI0             = 0xFFFD0000;
SIPI1             = 0xFFFD4000;

/*SIUL2*/
SIUL2_PD          = 0xFFFC0004;

/*SMPU*/
SMPU0             = 0xFC010000;
SMPU1             = 0xFC014000;

/*SRX*/
SRX_0             = 0xFFE5C000;
SRX_1             = 0xFBE5C000;

/*SSCM*/
SSCM              = 0xFFFF8000;

/*STCU2*/
STCU2             = 0xFFF44000;

/*STM*/
STM_0             = 0xFC068000;
STM_1             = 0xFC06C000;
STM_2             = 0xFC070000;

/*SWT*/
SWT_0             = 0xFC050000;
SWT_1             = 0xFC054000;
SWT_2             = 0xFC058000;
SWT_3             = 0xFC05C000;

/*TDM*/
TDM               = 0xFFF34000;

/*TTCAN*/
TTCAN             = 0xFFEDC000;

/*WKPU */
WKPU              = 0xFFF98000;

/*XBAR*/
XBAR_0            = 0xFC004000;
XBAR_1            = 0xFC008000;

/*XBIC*/
XBIC0             = 0xFC018000;
XBIC1             = 0xFC01C000;

/*XOSC*/
XOSC              = 0xFFFB0080;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2)
#ifdef LINK_RUN

/*CMU */
CMU_FXBAR         = 0xFBFB0200;
CMU_SXBAR         = 0xFBFB0240;
CMU_PBRIDGE       = 0xFBFB0280;
CMU_PER           = 0xFBFB02C0;
CMU_ADCSD         = 0xFBFB0300;
CMU_ADCSAR        = 0xFBFB0340;
CMU_SENT          = 0xFBFB0380;
CMU_PSI5_F189     = 0xFBFB03C0;
CMU_PSI5_F125     = 0xFBFB0400;
CMU_PSI5_1US      = 0xFBFB0440;
CMU_PLL           = 0xFFFB0200;

/*CRC*/
CRC_0             = 0xFFF64000;
CRC_1             = 0xFBF64000;

/*DMA*/
DMA               = 0xFC0A0000;
eDMA              = 0xFC0A0000;

/*DMAMUX*/
DMAMUX            = 0xFFF6C000;
DMAMUX_0          = 0xFFF6C000;
DMAMUX_1          = 0xFFF6C200;
DMAMUX_2          = 0xFFF6C400;
DMAMUX_3          = 0xFFF6C600;

/*DSPI*/
DSPI_2            = 0xFBE70000;
DSPI_5            = 0xFBE78000;
DSPI_0            = 0xFFE70000;
DSPI_1            = 0xFFE74000;
DSPI_4            = 0xFFE78000;

/*DTS*/
DTS               = 0xFFF38000;

/*FCCU*/
FCCU              = 0xFBF58000;

/*FEC*/
FEC               = 0xFC0B0004;

/*FLASH*/
FLASH             = 0xFFFE0000;

/*FR*/
FR                = 0xFFE50000;

/*GTM*/
GTM               = 0xFFD00000;

/*I2C*/
I2C0              = 0xFFE68000;

/*IMA*/
IMA               = 0xFFF54000;

/*INTC*/
INTC              = 0xFC040000;

/*JDC*/
JDC               = 0xFFF3C000;

/*JTAGM*/
JTAGM             = 0xFFF48000;

/*LFAST*/
LFAST_0           = 0xFFFD8000;
LFAST_1           = 0xFFFDC000;
LFAST_BD          = 0x0C804000;

/*LINFLEXD*/
LINFLEXD_2        = 0xFBE8C000;
LINFLEXD_15       = 0xFBEA8000;
LINFLEXD_0        = 0xFFE8C000;
LINFLEXD_1        = 0xFFE90000;
LINFLEXD_14       = 0xFFEA8000;

/*MC_CGM*/
MC_CGM            = 0xFFFB0700;

/*MC_ME*/
MC_ME             = 0xFFFB8000;

/*MC_PCU*/
MC_PCU            = 0xFFFA0040;

/*MC_RGM*/
MC_RGM            = 0xFFFA8000;

/*MCAN*/
MCAN_1            = 0xFFEE4000;
MCAN_2            = 0xFFEE8000;

/*MEMU*/
MEMU              = 0xFFF50000;

/*PASS*/
PASS              = 0xFFFF4000;

/*PBRIDGE*/
PBRIDGE_B         = 0xF8000000;
PBRIDGE_A         = 0xFC000000;

/*PFLASH*/
PFLASH            = 0xFC030000;

/*PMCDIG*/
PMCDIG            = 0xFFFA0400;

/*PIT*/
PIT0              = 0xFFF84000;
PIT1              = 0xFFF80000;

/*PLLDIG*/
PLLDIG            = 0xFFFB0100;

/*PRAM*/
PRAM              = 0xFC020000;

/*PSI5*/
PSI5_1            = 0xFBE40000;
PSI5_0            = 0xFFE40000;

/*SARADC*/
SARADC_2          = 0xFBE08000;
SARADC_6          = 0xFBE18000;
SARADC_0          = 0xFFE00000;
SARADC_4          = 0xFFE10000;
SARADC_B          = 0xFFE3C000;

/*SDADC*/
SDADC_0           = 0xFFF0C000;
SDADC_2           = 0xFFF10000;
SDADC_3           = 0xFBF10000;

/*SEMA42*/
SEMA42            = 0xFC03C000;

/*SIPI*/
SIPI              = 0xFFFD0000;

/*SIUL2*/
SIUL2_PD          = 0xFFFC0004;
SIUL2_BD          = 0x0C800004;

/*SMPU*/
SMPU0             = 0xFC010000;
SMPU1             = 0xFC014000;

/*SRX*/
SRX_0             = 0xFFE5C000;
SRX_1             = 0xFBE5C000;

/*SSCM*/
SSCM              = 0xFFFF8000;

/*STCU2*/
STCU2             = 0xFFF44000;

/*STM*/
STM_0             = 0xFC068000;
STM_2             = 0xFC070000;

/*SWT*/
SWT_0             = 0xFC050000;
SWT_2             = 0xFC058000;
SWT_3             = 0xFC05C000;

/*TTCAN*/
TTCAN             = 0xFFEDC000;

/*WKPU */
WKPU              = 0xFFF98000;

/*XBAR*/
XBAR_0            = 0xFC004000;
XBAR_1            = 0xFC008000;
XBAR_BD           = 0x0C810000;

/*XBIC*/
XBIC0             = 0xFC018000;
XBIC1             = 0xFC01C000;

/*XOSC*/
XOSC              = 0xFFFB0080;

#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV2_C2)
#ifdef LINK_RUN

/* CCCU */
CCCU              = 0xFFF04000;

/*CMU */
CMU_FXBAR         = 0xFBFB0200;
CMU_SXBAR         = 0xFBFB0240;
CMU_PBRIDGE       = 0xFBFB0280;
CMU_PER           = 0xFBFB02C0;
CMU_ADCSD         = 0xFBFB0300;
CMU_ADCSAR        = 0xFBFB0340;
CMU_SENT          = 0xFBFB0380;
CMU_PSI5_F189     = 0xFBFB03C0;
CMU_PSI5_F125     = 0xFBFB0400;
CMU_PSI5_1US      = 0xFBFB0440;
CMU_PLL           = 0xFFFB0200;

/*CRC*/
CRC_0             = 0xFFF64000;
CRC_1             = 0xFBF64000;

/*DMA*/
DMA               = 0xFC0A0000;
eDMA              = 0xFC0A0000;

/*DMAMUX*/
DMAMUX            = 0xFFF6C000;
DMAMUX_0          = 0xFFF6C000;
DMAMUX_1          = 0xFFF6C200;
DMAMUX_2          = 0xFFF6C400;
DMAMUX_3          = 0xFFF6C600;

/*DSPI*/
DSPI_2            = 0xFBE70000;
DSPI_5            = 0xFBE78000;
DSPI_0            = 0xFFE70000;
DSPI_1            = 0xFFE74000;
DSPI_4            = 0xFFE78000;

/*DTS*/
DTS               = 0xFFF38000;

/*FCCU*/
FCCU              = 0xFBF58000;

/*FEC*/
FEC               = 0xFC0B0004;

/*FLASH*/
FLASH             = 0xFFFE0000;

/*FR*/
FR                = 0xFFE50000;

/*GTM*/
GTM               = 0xFFD00000;

/*I2C*/
I2C0              = 0xFFE68000;

/*IMA*/
IMA               = 0xFFF54000;

/*INTC*/
INTC              = 0xFC040000;

/*IRCOSC*/
IRCOSC            = 0xFFFB0000;

/*JDC*/
JDC               = 0xFFF3C000;

/*JTAGM*/
JTAGM             = 0xFFF48000;

/*LFAST*/
LFAST_0           = 0xFFFD8000;
LFAST_1           = 0xFFFDC000;

/*LINFLEXD*/
LINFLEXD_2        = 0xFBE8C000;
LINFLEXD_15       = 0xFBEA8000;
LINFLEXD_0        = 0xFFE8C000;
LINFLEXD_1        = 0xFFE90000;
LINFLEXD_14       = 0xFFEA8000;

/*MC_CGM*/
MC_CGM            = 0xFFFB0700;

/*MC_ME*/
MC_ME             = 0xFFFB8000;

/*MC_PCU*/
MC_PCU            = 0xFFFA0040;

/*MC_RGM*/
MC_RGM            = 0xFFFA8000;

/*MCAN*/
MCAN_1            = 0xFFEE4000;
MCAN_2            = 0xFFEE8000;

/*MEMU*/
MEMU              = 0xFFF50000;

/*PASS*/
PASS              = 0xFFFF4000;

/*PBRIDGE*/
PBRIDGE_B         = 0xF8000000;
PBRIDGE_A         = 0xFC000000;

/*PCM*/
PCM               = 0xFC028000;

/*PFLASH*/
PFLASH            = 0xFC030000;

/*PMCDIG*/
PMCDIG            = 0xFFFA0400;

/*PIT*/
PIT0              = 0xFFF84000;
PIT1              = 0xFFF80000;

/*PLLDIG*/
PLLDIG            = 0xFFFB0100;

/*PMCDIG*/
PMCDIG            = 0xFFFA0400;

/*PRAM*/
PRAM              = 0xFC020000;

/*PSI5*/
PSI5_1            = 0xFBE40000;
PSI5_0            = 0xFFE40000;

/*REG_PROT*/
REG_PROT          = 0x3800;

/*SARADC*/
SARADC_2          = 0xFBE08000;
SARADC_6          = 0xFBE18000;
SARADC_0          = 0xFFE00000;
SARADC_4          = 0xFFE10000;
SARADC_B          = 0xFFE3C000;

/*SDADC*/
SDADC_0           = 0xFFF0C000;
SDADC_2           = 0xFFF10000;
SDADC_3           = 0xFBF10000;

/*SEMA42*/
SEMA42            = 0xFC03C000;

/*SIPI*/
SIPI0              = 0xFFFD0000;

/*SIUL2*/
SIUL2_PD          = 0xFFFC0004;

/*SMPU*/
SMPU0             = 0xFC010000;
SMPU1             = 0xFC014000;

/*SRX*/
SRX_0             = 0xFFE5C000;
SRX_1             = 0xFBE5C000;

/*SSCM*/
SSCM              = 0xFFFF8000;

/*STCU2*/
STCU2             = 0xFFF44000;

/*STM*/
STM_0             = 0xFC068000;
STM_2             = 0xFC070000;

/*SWT*/
SWT_0             = 0xFC050000;
SWT_2             = 0xFC058000;
SWT_3             = 0xFC05C000;

/* TDM */
TDM               = 0xFFF34000;

/* TTCAN */
TTCAN             = 0xFFEDC000;

/*WKPU */
WKPU              = 0xFFF98000;

/*XBAR*/
XBAR_0            = 0xFC004000;
XBAR_1            = 0xFC008000;

/*XBIC*/
XBIC0             = 0xFC018000;
XBIC1             = 0xFC01C000;

/*XOSC*/
XOSC              = 0xFFFB0080;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4)
#ifdef LINK_RUN

/*AMU*/
AMU               = 0xFC0D0000;
AMU0              = 0xFC0D0000;
AMU1              = 0xFC0D0080;

/*C3*/
C3                = 0xA3F80000;

/*CMU */
CMU_FXBAR         = 0xFBFB0200;
CMU_SXBAR         = 0xFBFB0240;
CMU_PBRIDGE       = 0xFBFB0280;
CMU_PER           = 0xFBFB02C0;
CMU_ADCSD         = 0xFBFB0300;
CMU_ADCSAR        = 0xFBFB0340;
CMU_SENT          = 0xFBFB0380;
CMU_PSI5_F189     = 0xFBFB03C0;
CMU_PSI5_F125     = 0xFBFB0400;
CMU_PSI5_1US      = 0xFBFB0440;
CMU_CORE          = 0xFBFB0480;
CMU_CLKOUT        = 0xFBFB04C0;
CMU_PLL           = 0xFFFB0200;
CMU_HSM           = 0xA3F8C000;

 /*CRC*/
CRC_0             = 0xFFF64000;
CRC_1             = 0xFBF64000;

/*DMA*/
DMA               = 0xFC0A0000;
eDMA              = 0xFC0A0000;

/*DMAMUX*/
DMAMUX            = 0xFFF6C000;
DMAMUX_0          = 0xFFF6C000;
DMAMUX_1          = 0xFFF6C200;
DMAMUX_2          = 0xFFF6C400;
DMAMUX_3          = 0xFFF6C600;
DMAMUX_4          = 0xFFF6C800;
DMAMUX_5          = 0xFFF6CA00;
DMAMUX_6          = 0xFFF6CC00;
DMAMUX_7          = 0xFFF6CE00;
DMAMUX_8          = 0xFFF6D000;
DMAMUX_9          = 0xFFF6D200;

/*DSPI*/
DSPI_2            = 0xFBE70000;
DSPI_3            = 0xFBE74000;
DSPI_5            = 0xFBE78000;
DSPI_0            = 0xFFE70000;
DSPI_1            = 0xFFE74000;
DSPI_4            = 0xFFE78000;
DSPI_6            = 0xFFE7C000;
DSPI_12           = 0xFFE88000;

/*DTS*/
DTS               = 0xFFF38000;

/*EBI*/
EBI               = 0xFFFF0000;

/*FCCU*/
FCCU              = 0xFBF58000;

/*FEC*/
FEC               = 0xFC0B0004;

/*FLASH*/
FLASH             = 0xFFFE0000;

/*FR*/
FR                = 0xFFE50000;
FR0               = 0xFFE50000;
FR1               = 0xFBE50000;

/*GTM*/
GTM               = 0xFFD00000;

/*HSBI*/
HSBI              = 0xFEED0000;

/*HSM2HOST*/
HSM2HOST          = 0xA3F88000;

/*HSM */
HSM               = 0xA3F84000;

/*I2C*/
I2C1              = 0xFBE68000;
I2C0              = 0xFFE68000;

/*IMA*/
IMA               = 0xFFF54000;

/*INTC*/
INTC              = 0xFC040000;
INTC_HSM          = 0xA3F48000;

/*JDC*/
JDC               = 0xFFF3C000;

/*JTAGM*/
JTAGM             = 0xFFF48000;

/*LFAST*/
LFAST_0           = 0xFFFD8000;
LFAST_1           = 0xFFFDC000;

/*LINFLEXD*/
LINFLEXD_2        = 0xFBE8C000;
LINFLEXD_15       = 0xFBEA8000;
LINFLEXD_0        = 0xFFE8C000;
LINFLEXD_1        = 0xFFE90000;
LINFLEXD_14       = 0xFFEA8000;
LINFLEXD_16       = 0xFFEAC000;

/*MC_CGM*/
MC_CGM            = 0xFFFB0700;

/*MC_ME*/
MC_ME             = 0xFFFB8000;

/*MC_PCU*/
MC_PCU            = 0xFFFA0040;

/*RGM*/
MC_RGM            = 0xFFFA8000;

/*MCAN*/
MCAN_1            = 0xFFEE4000;
MCAN_2            = 0xFFEE8000;
MCAN_3            = 0xFFEEC000;
MCAN_4            = 0xFFEF0000;

/*MEMU*/
MEMU              = 0xFFF50000;

/*PASS*/
PASS              = 0xFFFF4000;

/*PBRIDGE*/
PBRIDGE_B         = 0xF8000000;
PBRIDGE_A         = 0xFC000000;

/*PCM*/
PCM               = 0xFC028004;

/*PFLASH*/
PFLASH            = 0xFC030000;

/*PIT*/
PIT0              = 0xFFF84000;
PIT1              = 0xFFF80000;
PIT_HSM           = 0xA3F18000;

/*PMCDIG*/
PMCDIG            = 0xFFFA0400;

/*PLLDIG*/
PLLDIG            = 0xFFFB0100;

/*PRAM*/
PRAM              = 0xFC020000;

/*PSI5*/
PSI5_1            = 0xFBE40000;
PSI5_0            = 0xFFE40000;

/*RCOSC*/
RCOSC             = 0xFFFB0000;

/*REG_PROT*/
REG_PROT          = 0x3800;

/*SARADC*/
SARADC_1          = 0xFBE04000;
SARADC_2          = 0xFBE08000;
SARADC_3          = 0xFBE0C000;
SARADC_5          = 0xFBE14000;
SARADC_6          = 0xFBE18000;
SARADC_7          = 0xFBE1C000;
SARADC_8          = 0xFBE20000;
SARADC_9          = 0xFBE24000;
SARADC_10         = 0xFBE28000;
SARADC_0          = 0xFFE00000;
SARADC_4          = 0xFFE10000;
SARADC_B          = 0xFFE3C000;

/*SDADC*/
SDADC_0           = 0xFFF0C000;
SDADC_1           = 0xFBF0C000;
SDADC_3           = 0xFBF10000;
SDADC_5           = 0xFBF14000;
SDADC_7           = 0xFBF18000;
SDADC_9           = 0xFBF1C000;
SDADC_2           = 0xFFF10000;
SDADC_4           = 0xFFF14000;
SDADC_6           = 0xFFF18000;
SDADC_8           = 0xFFF1C000;

/*SEMA42*/
SEMA42            = 0xFC03C000;

/*SIPI*/
SIPI              = 0xFFFD0000;

/*SIUL2*/
SIUL2_PD          = 0xFFFC0004;
SIUL2_BD          = 0x0C800000;

/*SMPU*/
SMPU0             = 0xFC010000;
SMPU1             = 0xFC014000;
SMPU_HSM          = 0xA3F10000;

/*SRX*/
SRX_0             = 0xFFE5C000;
SRX_1             = 0xFBE5C000;

/*SSCM*/
SSCM              = 0xFFFF8000;

/*STCU2*/
STCU2             = 0xFFF44000;

/*STM*/
STM_0             = 0xFC068000;
STM_1             = 0xFC06C000;
STM_2             = 0xFC070000;

/*SWT*/
SWT_0             = 0xFC050000;
SWT_1             = 0xFC054000;
SWT_2             = 0xFC058000;
SWT_3             = 0xFC05C000;

/*TDM */
TDM               = 0xFFF34000;

/*TTCAN*/
TTCAN             = 0xFFEDC000;

/*WKPU */
WKPU              = 0xFFF98000;

/*XBAR*/
XBAR_0            = 0xFC004000;
XBAR_1            = 0xFC008000;

/*XBIC */
XBIC0             = 0xFC018000;
XBIC1             = 0xFC01C000;

/*XOSC*/
XOSC              = 0xFFFB0080;
#endif

#elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV4_C2)
#ifdef LINK_RUN

/*AMU*/
AMU               = 0xFC0D0000;
AMU0              = 0xFC0D0000;
AMU1              = 0xFC0D0100;

/*C3*/
C3                = 0xA3F80000;

/*CMU */
CMU_FXBAR         = 0xFBFB0200;
CMU_SXBAR         = 0xFBFB0240;
CMU_PBRIDGE       = 0xFBFB0280;
CMU_PER           = 0xFBFB02C0;
CMU_ADCSD         = 0xFBFB0300;
CMU_ADCSAR        = 0xFBFB0340;
CMU_SENT          = 0xFBFB0380;
CMU_PSI5_F189     = 0xFBFB03C0;
CMU_PSI5_F125     = 0xFBFB0400;
CMU_PSI5_1US      = 0xFBFB0440;
CMU_CORE          = 0xFBFB0480;
CMU_CLKOUT        = 0xFBFB04C0;
CMU_PLL           = 0xFFFB0200;
CMU_HSM           = 0xA3F8C000;

 /*CRC*/
CRC_0             = 0xFFF64000;
CRC_1             = 0xFBF64000;

/*DMA*/
DMA               = 0xFC0A0000;
DMA0              = 0xFC0A0000;
DMA1              = 0xFC0A4000;
eDMA              = 0xFC0A0000;

/*DMAMUX*/
DMAMUX            = 0xFFF6C000;
DMAMUX_0          = 0xFFF6C000;
DMAMUX_1          = 0xFFF6C200;
DMAMUX_2          = 0xFFF6C400;
DMAMUX_3          = 0xFFF6C600;
DMAMUX_4          = 0xFFF6C800;
DMAMUX_5          = 0xFFF6CA00;
DMAMUX_6          = 0xFFF6CC00;
DMAMUX_7          = 0xFFF6CE00;
DMAMUX_8          = 0xFFF6D000;
DMAMUX_9          = 0xFFF6D200;

/*DSPI*/
DSPI_2            = 0xFBE70000;
DSPI_3            = 0xFBE74000;
DSPI_5            = 0xFBE78000;
DSPI_0            = 0xFFE70000;
DSPI_1            = 0xFFE74000;
DSPI_4            = 0xFFE78000;
DSPI_6            = 0xFFE7C000;
DSPI_12           = 0xFFE88000;

/*DTS*/
DTS               = 0xFFF38000;

/*DWPU */
DWPU              = 0xC80C000;

/*EBI*/
EBI               = 0xFFFF0000;

/*FCCU*/
FCCU              = 0xFBF58000;

/*FEC*/
FEC               = 0xFC0B0004;

/*FLASH*/
FLASH             = 0xFFFE0000;

/*FR*/
FR                = 0xFFE50000;
FR0               = 0xFFE50000;
FR1               = 0xFBE50000;

/*GTM*/
GTM               = 0xFFD00000;

/*HSBI*/
HSBI              = 0xFEED0000;

/*HSM2HOST*/
HSM2HOST          = 0xA3F88000;

/*HSM */
HSM               = 0xA3F84000;

/*I2C*/
I2C1              = 0xFBE68000;
I2C0              = 0xFFE68000;

/*IMA*/
IMA               = 0xFFF54000;

/*INTC*/
INTC              = 0xFC040000;
INTC_HSM          = 0xA3F48000;

/*IRCOSC */
IRCOSC            = 0xFFFB0000;

/*JDC*/
JDC               = 0xFFF3C000;

/*JTAGM*/
JTAGM             = 0xFFF48000;

/*LFAST*/
LFAST_0           = 0xFFFD8000;
LFAST_1           = 0xFFFDC000;

/*LINFLEXD*/
LINFLEXD_2        = 0xFBE8C000;
LINFLEXD_15       = 0xFBEA8000;
LINFLEXD_0        = 0xFFE8C000;
LINFLEXD_1        = 0xFFE90000;
LINFLEXD_14       = 0xFFEA8000;
LINFLEXD_16       = 0xFFEAC000;

/*MC_CGM*/
MC_CGM            = 0xFFFB0680;

/*MC_ME*/
MC_ME             = 0xFFFB8000;

/*MC_PCU*/
MC_PCU            = 0xFFFA0040;

/*RGM*/
MC_RGM            = 0xFFFA8000;

/*MCAN*/
MCAN_1            = 0xFFEE4000;
MCAN_2            = 0xFFEE8000;
MCAN_3            = 0xFFEEC000;
MCAN_4            = 0xFFEF0000;

/*MEMU*/
MEMU              = 0xFFF50000;

/*PASS*/
PASS              = 0xFFFF4000;

/*PBRIDGE*/
PBRIDGE_B         = 0xF8000000;
PBRIDGE_A         = 0xFC000000;

/*PCM*/
PCM               = 0xFC028000;

/*PFLASH*/
PFLASH            = 0xFC030000;

/*PIT*/
PIT0              = 0xFFF84000;
PIT1              = 0xFFF80000;
PIT_HSM           = 0xA3F18000;

/*PMCDIG*/
PMCDIG            = 0xFFFA0400;

/*PLLDIG*/
PLLDIG            = 0xFFFB0100;

/*PRAM*/
PRAM              = 0xFC020000;

/*PSI5*/
PSI5_1            = 0xFBE40000;
PSI5_0            = 0xFFE40000;

/*PSI5s */
PSI5S             = 0xFBF74000;

/*RCOSC*/
RCOSC             = 0xFFFB0000;

/*REG_PROT*/
REG_PROT          = 0x3800;

/*SARADC*/
SARADC_1          = 0xFBE04000;
SARADC_2          = 0xFBE08000;
SARADC_3          = 0xFBE0C000;
SARADC_5          = 0xFBE14000;
SARADC_6          = 0xFBE18000;
SARADC_7          = 0xFBE1C000;
SARADC_8          = 0xFBE20000;
SARADC_9          = 0xFBE24000;
SARADC_10         = 0xFBE28000;
SARADC_0          = 0xFFE00000;
SARADC_4          = 0xFFE10000;
SARADC_B          = 0xFFE3C000;

/*SDADC*/
SDADC_0           = 0xFFF0C000;
SDADC_1           = 0xFBF0C000;
SDADC_3           = 0xFBF10000;
SDADC_5           = 0xFBF14000;
SDADC_7           = 0xFBF18000;
SDADC_9           = 0xFBF1C000;
SDADC_2           = 0xFFF10000;
SDADC_4           = 0xFFF14000;
SDADC_6           = 0xFFF18000;
SDADC_8           = 0xFFF1C000;

/*SEMA42*/
SEMA42            = 0xFC03C000;

/*SIPI*/
SIPI0             = 0xFFFD0000;
SIPI1             = 0xFFFD4000;

/*SIUL2*/
SIUL2_PD          = 0xFFFC0004;
SIUL2_BD          = 0x0C800000;

/*SMPU*/
SMPU0             = 0xFC010000;
SMPU1             = 0xFC014000;
SMPU_HSM          = 0xA3F10000;

/*SRX*/
SRX_0             = 0xFFE5C000;
SRX_1             = 0xFBE5C000;

/*SSCM*/
SSCM              = 0xFFFF8000;

/*STCU2*/
STCU2             = 0xFFF44000;

/*STM*/
STM_0             = 0xFC068000;
STM_1             = 0xFC06C000;
STM_2             = 0xFC070000;

/*SWT*/
SWT_0             = 0xFC050000;
SWT_1             = 0xFC054000;
SWT_2             = 0xFC058000;
SWT_3             = 0xFC05C000;

/*TDM */
TDM               = 0xFFF34000;

/*TTCAN*/
TTCAN             = 0xFFEDC000;

/*WKPU */
WKPU              = 0xFFF98000;

/*XBAR*/
XBAR_0            = 0xFC004000;
XBAR_1            = 0xFC008000;

/*XBIC */
XBIC0             = 0xFC018000;
XBIC1             = 0xFC01C000;

/*XOSC*/
XOSC              = 0xFFFB0080;
#endif

#elif  (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
#ifdef LINK_RUN

/*AMU*/
AMU                    = 0xF40D0000;
AMU0                   = 0xF40D0000;
AMU1                   = 0xF40D0100;

/*BODY_CTU*/
BODY_CTU_0             = 0xF7C30000;

/*CCCU */
CCCU                   = 0xF7F04000;

/*CMU */
CMU_PLL0_XOSC_IRCOSC   = 0xF7FB0200;
CMU_CORE_XBAR_BD       = 0xFBFB0200;
CMU_HPBM               = 0xFBFB0240;
CMU_PBRIDGE            = 0xFBFB0280;
CMU_GTM                = 0xFBFB02C0;
CMU_ADCSD              = 0xFBFB0300;
CMU_ADCSAR             = 0xFBFB0340;
CMU_SENT               = 0xFBFB0380;
CMU_PSI5_F189          = 0xFBFB03C0;
CMU_PSI5_F125          = 0xFBFB0400;
CMU_PSI5_1US           = 0xFBFB0440;
CMU_FBRIDGE            = 0xFBFB0480;
CMU_EMIOS              = 0xFBFB04C0;
CMU_ECTU               = 0xFBFB0500;

 /*CRC*/
CRC_0                  = 0xF7F64000;
CRC_1                  = 0xFBF64000;

/*DMA*/
eDMA_0                 = 0xFC0A0000;
eDMA_1                 = 0xF40A4000;

/*DMAMUX*/
DMAMUX_0               = 0xF7F6C000;
DMAMUX_1               = 0xFBF6C000;
DMAMUX_2               = 0xF7F6C200;
DMAMUX_3               = 0xFBF6C200;
DMAMUX_4               = 0xF7F6C400;
DMAMUX_5               = 0xFBF6C400;

/*DSPI*/
DSPI_0                 = 0xF7E70000;
DSPI_1                 = 0xFBE70000;
DSPI_2                 = 0xF7E74000;
DSPI_3                 = 0xFBE74000;
DSPI_4                 = 0xF7E78000;
DSPI_5                 = 0xFBE78000;
DSPI_6                 = 0xF7E7C000;
DSPI_7                 = 0xFBE7C000;
DSPI_8                 = 0xF7E80000;
DSPI_9                 = 0xFBE80000;

/*DTS*/
DTS                    = 0xF7F38000;

/*FCCU*/
FCCU                   = 0xFBF58000;

/*EMIOS*/
EMIOS_0                = 0xF7C38000;
EMIOS_1                = 0xFBC38000;

/*FCCU*/
FCCU                   = 0xFBF58000;

/*FEC*/
FEC                    = 0xF7C54004;
FEC_0                  = 0xF7C54004;
FEC_1                  = 0xFBC54004;

/*FLASH*/
FLASH                  = 0xF7FE0000;

/*FR*/
FR                     = 0xF7E50000;
FR0                    = 0xF7E50000;
FR1                    = 0xFBE50000;

/*GTM*/
GTM                    = 0xF7D00000;

/*I2C*/
I2C0                   = 0xF7E68000;

/*IMA*/
IMA                    = 0xF7F54000;

/*INTC*/
INTC                   = 0xFC040000;
INTC_0                 = 0xFC040000;
INTC_1                 = 0xF4044000;

/*IRCOSC*/
IRCOSC                 = 0xF7FB0000;

/*JDC*/
JDC                    = 0xF7F3C000;

/*JTAGM*/
JTAGM                  = 0xF7F48000;

/*LFAST*/
LFAST_0                = 0xF7FD8000;
LFAST_1                = 0xFBFD8000;

/*LINFLEXD*/
LINFLEXD_0             = 0xF7E8C000;
LINFLEXD_1             = 0xFBE8C000;
LINFLEXD_2             = 0xF7E90000;
LINFLEXD_3             = 0xFBE90000;
LINFLEXD_4             = 0xF7E94000;
LINFLEXD_5             = 0xFBE94000;
LINFLEXD_6             = 0xF7E98000;
LINFLEXD_7             = 0xFBE98000;
LINFLEXD_8             = 0xF7E9C000;
LINFLEXD_9             = 0xFBE9C000;
LINFLEXD_10            = 0xF7EA0000;
LINFLEXD_11            = 0xFBEA0000;
LINFLEXD_12            = 0xF7EA4000;
LINFLEXD_13            = 0xFBEA4000;
LINFLEXD_14            = 0xF7EA8000;
LINFLEXD_15            = 0xFBEA8000;

/*LPRCOSC*/
LPRCOSC                = 0xF7FB0040;

/*MC_CGM*/
MC_CGM                 = 0xF7FB0680;

/*MC_ME*/
MC_ME                  = 0xF7FB8000;

/*MC_PCU*/
MC_PCU                 = 0xF7FA0000;

/*MC_RGM*/
MC_RGM                 = 0xF7FA8000;

/*MCAN*/
MCAN0_1                = 0xF7EE8000;
MCAN0_2                = 0xF7EEC000;
MCAN0_3                = 0xF7EF0000;
MCAN_1                 = 0xFBEE4000;
MCAN_2                 = 0xFBEE8000;
MCAN_3                 = 0xFBEEC000;
MCAN_4                 = 0xFBEF0000;

/*MEMU*/
MEMU                   = 0xF7F50000;

/*PASS*/
PASS                   = 0xF7FF4000;

/*PBRIDGE*/
PBRIDGE_C              = 0xF4000000;
PBRIDGE_B              = 0xF8000000;
PBRIDGE_A              = 0xFC000000;

/*PCM*/
PCM                    = 0xF4028000;

/*PFLASH*/
PFLASH                 = 0xF4030000;
PFLASH_0               = 0xF4030000;
PFLASH_1               = 0xF4034000;

/*PMCDIG*/
PMCDIG                 = 0xF7FA0400;

/*PIT*/
PIT0                   = 0xF7F84000;
PIT1                   = 0xFBF84000;

/*PLLDIG*/
PLLDIG                 = 0xF7FB0100;

/*PRAM*/
PRAM                   = 0xF4020000;
PRAM0                  = 0xF4020000;
PRAM1                  = 0xF4024000;
PRAM2                  = 0xF40A8000;
PRAM3                  = 0xF40AC000;

/*PSI5*/
PSI5_1                 = 0xFBE40000;
PSI5_0                 = 0xF7E40000;

/*PSI5S*/
PSI5S                  = 0xF7F78000;

/*RTC_API*/
RTC_API                = 0xF7F94000;

/*SARADC*/
SARADC_1               = 0xFBE00000;
SARADC_2               = 0xF7E04000;
SARADC_3               = 0xFBE04000;
SARADC_0               = 0xF7E00000;
SARADC_B               = 0xF7E3C000;
SARADC_10BIT_0         = 0xF7E20000;
SARADC_10BIT_1         = 0xFBE20000;
SARADC_10BIT_STDBY     = 0xF7E34000;

/*SDADC*/
SDADC_0                = 0xF7F0C000;
SDADC_1                = 0xFBF0C000;
SDADC_2                = 0xF7F10000;
SDADC_3                = 0xFBF10000;
SDADC_4                = 0xF7F14000;
SDADC_5                = 0xFBF14000;

/*SEMA42*/
SEMA42                 = 0xFC03C000;

/*SIPI*/
SIPI0                  = 0xF7FD0000;
SIPI1                  = 0xFBFD0000;

/*SIUL2*/
SIUL2_PD               = 0xF7FC0004;

/*SMPU*/
SMPU0                  = 0xFC010000;
SMPU1                  = 0xF4014000;

/*SRX*/
SRX_0                  = 0xF7E5C000;
SRX_1                  = 0xFBE5C000;

/*SSCM*/
SSCM                   = 0xF7FF8000;

/*STCU2*/
STCU2                  = 0xF7F44000;

/*STDBY_CTU*/
STDBY_CTU              = 0xF7C34000;

/*STM*/
STM_0                  = 0xFC068000;
STM_1                  = 0xFC06C000;
STM_2                  = 0xF4070000;

/*SWT*/
SWT_0                  = 0xFC050000;
SWT_1                  = 0xFC054000;
SWT_2                  = 0xF4058000;
SWT_3                  = 0xF405C000;
SWT_4                  = 0xFC060000;

/*TDM*/
TDM                    = 0xF40E4000;

/*TTCAN*/
TTCAN                  = 0xF7EDC000;

/*WKPU */
WKPU                   = 0xF7F98000;

/*XBAR*/
XBAR_0                 = 0xF4004000;
XBAR_1                 = 0xF4008000;

/*XBIC*/
XBIC0                  = 0xF4018000;
XBIC1                  = 0xF401C000;
XBIC2                  = 0xF40B0000;

/*XOSC*/
XOSC                   = 0xF7FB0080;

#endif

#else
#error "UNSUPPORTED MCU_RB_MACHINE_TYPE!"

/* MCU_RB_MACHINE_SUBTYPE */
#endif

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
