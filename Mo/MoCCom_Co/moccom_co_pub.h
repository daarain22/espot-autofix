/* EasyCASE V6.5 14.06.2011 19:29:00 */
/* EasyCASE O
If=horizontal
LevelNumbers=no
LineNumbers=no
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,80,4,-11,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Arial,,110,4,-89,0,400,0,0,0,0,0,0,3,2,1,34,600,600
LastLevelId=14 */
/* EasyCASE ( 1
   MoCCom_Co_pub.h */
/*<RBHead>
 ************************************************************************* 
 *                                                                       * 
 *                      ROBERT BOSCH GMBH                                * 
 *                          STUTTGART                                    * 
 *                                                                       * 
 *          Alle Rechte vorbehalten - All rights reserved                * 
 *                                                                       * 
 ************************************************************************* 
                                                                                                                                                    
 ************************************************************************* 
 *    Administrative Information (automatically filled in by eASEE)      * 
 ************************************************************************* 
 *      
 * $Filename__:$ 
 * 
 * $Author____:$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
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
 ************************************************************************* 
 * 
 * $UniqueName:$ 
 * $Component_:$ 
 * 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $History$ 
 * 
 ************************************************************************* 
 </RBHead>*/
#ifndef _MOCCOM_CO_PUB_H                                           /* protect multiple includes */
#define _MOCCOM_CO_PUB_H
/* EasyCASE - */
/*
***************************************************************************************************
* defines
***************************************************************************************************
*/

/* General */
#define MO_ZERO 0

/* Constants for Shift operations */
#define   MO_SHIFT01   0x01
#define   MO_SHIFT02   0x02
#define   MO_SHIFT03   0x03
#define   MO_SHIFT04   0x04
#define   MO_SHIFT05   0x05
#define   MO_SHIFT06   0x06
#define   MO_SHIFT07   0x07
#define   MO_SHIFT08   0x08
#define   MO_SHIFT09   0x09
#define   MO_SHIFT10   0x0A
#define   MO_SHIFT11   0x0B
#define   MO_SHIFT12   0x0C
#define   MO_SHIFT13   0x0D
#define   MO_SHIFT14   0x0E
#define   MO_SHIFT15   0x0F
#define   MO_SHIFT16   0x10
#define   MO_SHIFT17   0x11
#define   MO_SHIFT18   0x12
#define   MO_SHIFT19   0x13
#define   MO_SHIFT20   0x14
#define   MO_SHIFT21   0x15
#define   MO_SHIFT22   0x16
#define   MO_SHIFT23   0x17
#define   MO_SHIFT24   0x18
#define   MO_SHIFT25   0x19
#define   MO_SHIFT26   0x1A
#define   MO_SHIFT27   0x1B
#define   MO_SHIFT28   0x1C
#define   MO_SHIFT29   0x1D
#define   MO_SHIFT30   0x1E
#define   MO_SHIFT31   0x1F

/* Single Bit Access Masks */
/* Attention: Do not use for Bit- Access in Status-Flag Bytes */

#define   MO_BIT00_MSK   0x00000001   /* Bit Pattern: 0000 0000 0000 0000 0000 0000 0000 0001 */
#define   MO_BIT01_MSK   0x00000002   /* Bit Pattern: 0000 0000 0000 0000 0000 0000 0000 0010 */
#define   MO_BIT02_MSK   0x00000004   /* Bit Pattern: 0000 0000 0000 0000 0000 0000 0000 0100 */
#define   MO_BIT03_MSK   0x00000008   /* Bit Pattern: 0000 0000 0000 0000 0000 0000 0000 1000 */
#define   MO_BIT04_MSK   0x00000010   /* Bit Pattern: 0000 0000 0000 0000 0000 0000 0001 0000 */
#define   MO_BIT05_MSK   0x00000020   /* Bit Pattern: 0000 0000 0000 0000 0000 0000 0010 0000 */
#define   MO_BIT06_MSK   0x00000040   /* Bit Pattern: 0000 0000 0000 0000 0000 0000 0100 0000 */
#define   MO_BIT07_MSK   0x00000080   /* Bit Pattern: 0000 0000 0000 0000 0000 0000 1000 0000 */
#define   MO_BIT08_MSK   0x00000100   /* Bit Pattern: 0000 0000 0000 0000 0000 0001 0000 0000 */
#define   MO_BIT09_MSK   0x00000200   /* Bit Pattern: 0000 0000 0000 0000 0000 0010 0000 0000 */
#define   MO_BIT10_MSK   0x00000400   /* Bit Pattern: 0000 0000 0000 0000 0000 0100 0000 0000 */
#define   MO_BIT11_MSK   0x00000800   /* Bit Pattern: 0000 0000 0000 0000 0000 1000 0000 0000 */
#define   MO_BIT12_MSK   0x00001000   /* Bit Pattern: 0000 0000 0000 0000 0001 0000 0000 0000 */
#define   MO_BIT13_MSK   0x00002000   /* Bit Pattern: 0000 0000 0000 0000 0010 0000 0000 0000 */
#define   MO_BIT14_MSK   0x00004000   /* Bit Pattern: 0000 0000 0000 0000 0100 0000 0000 0000 */
#define   MO_BIT15_MSK   0x00008000   /* Bit Pattern: 0000 0000 0000 0000 1000 0000 0000 0000 */
#define   MO_BIT16_MSK   0x00010000   /* Bit Pattern: 0000 0000 0000 0001 0000 0000 0000 0000 */
#define   MO_BIT17_MSK   0x00020000   /* Bit Pattern: 0000 0000 0000 0010 0000 0000 0000 0000 */
#define   MO_BIT18_MSK   0x00040000   /* Bit Pattern: 0000 0000 0000 0100 0000 0000 0000 0000 */
#define   MO_BIT19_MSK   0x00080000   /* Bit Pattern: 0000 0000 0000 1000 0000 0000 0000 0000 */
#define   MO_BIT20_MSK   0x00100000   /* Bit Pattern: 0000 0000 0001 0000 0000 0000 0000 0000 */
#define   MO_BIT21_MSK   0x00200000   /* Bit Pattern: 0000 0000 0010 0000 0000 0000 0000 0000 */
#define   MO_BIT22_MSK   0x00400000   /* Bit Pattern: 0000 0000 0100 0000 0000 0000 0000 0000 */
#define   MO_BIT23_MSK   0x00800000   /* Bit Pattern: 0000 0000 1000 0000 0000 0000 0000 0000 */
#define   MO_BIT24_MSK   0x01000000   /* Bit Pattern: 0000 0001 0000 0000 0000 0000 0000 0000 */
#define   MO_BIT25_MSK   0x02000000   /* Bit Pattern: 0000 0010 0000 0000 0000 0000 0000 0000 */
#define   MO_BIT26_MSK   0x04000000   /* Bit Pattern: 0000 0100 0000 0000 0000 0000 0000 0000 */
#define   MO_BIT27_MSK   0x08000000   /* Bit Pattern: 0000 1000 0000 0000 0000 0000 0000 0000 */
#define   MO_BIT28_MSK   0x10000000   /* Bit Pattern: 0001 0000 0000 0000 0000 0000 0000 0000 */
#define   MO_BIT29_MSK   0x20000000   /* Bit Pattern: 0010 0000 0000 0000 0000 0000 0000 0000 */
#define   MO_BIT30_MSK   0x40000000   /* Bit Pattern: 0100 0000 0000 0000 0000 0000 0000 0000 */
#define   MO_BIT31_MSK   0x80000000   /* Bit Pattern: 1000 0000 0000 0000 0000 0000 0000 0000 */
/* EasyCASE - */
/*
***************************************************************************************************
* messages
***************************************************************************************************
*/
/* EasyCASE - */
/*
***************************************************************************************************
* Prototypes
***************************************************************************************************
*/
/* workaround for missing headerfile concept */
/* macro required in modules calling moccom-functions */
#ifndef _MEMLAY_H
#include "memlay.h"
#endif /* memlay.h */
/* end of workaround */

/* Extern declaration for MoCSOP variables */
MEMLAY_USE_PROTRAM(extern uint8, MoCSOP_stRdy);
MEMLAY_USE_PROTRAM(extern uint8, MoCSOP_stRdyCpl);

/* Interface for system control */
MEMLAY_USE_MO_CHCCODE(extern void MoCCom_IncErrCnt(void));
/* EasyCASE - */
/*
***************************************************************************************************
* type defs and enums
***************************************************************************************************
*/
/* EasyCASE - */
#endif /* _MOCCOM_CO_PUB_H */
/* EasyCASE ) */
