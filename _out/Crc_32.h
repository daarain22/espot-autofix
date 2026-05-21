/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


#ifndef CRC_32_H
#define CRC_32_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
/* Initial values for CRC calculation */
#define CRC_INITIAL_VALUE32             0xFFFFFFFF

/* XOR values for CRC result modification */
#define CRC_XOR_VALUE32                 0xFFFFFFFF

/* Implementation specific define, used as well for TABLE as for RUNTIME version */
/* size of transmitted junks via of the data stream */
#define  CRC_32_REVH04C11DB7_JUNK       8

/*
 **********************************************************************************************************************
 * TABLE Version
 **********************************************************************************************************************
 */
#define  CRC_32_TABLESIZE        256   /* CRC Table Size */
#define  CRC_32_TABLEMASK        0xFF  /* Implementation specific mask */


/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * TABLE Version
 **********************************************************************************************************************
 */
#define CRC_START_SEC_CONST_32
#include "Crc_MemMap.h"
extern const uint32 CRC_32_REVH04C11DB7_Tbl[];
#define CRC_STOP_SEC_CONST_32
#include "Crc_MemMap.h"

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
*/

#define CRC_START_SEC_CODE
#include "Crc_MemMap.h"
extern uint32 Crc_CalculateCRC32(const uint8* Crc_DataPtr, uint32 Crc_Length, uint32 Crc_StartValue32,
                                 boolean Crc_IsFirstCall);
#define CRC_STOP_SEC_CODE
#include "Crc_MemMap.h"


/* CRC_32_H */
#endif
