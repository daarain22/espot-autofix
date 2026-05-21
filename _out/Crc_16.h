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


#ifndef CRC_16_H
#define CRC_16_H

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
#define CRC_INITIAL_VALUE16      0xFFFF

/* XOR values for CRC result modification */
#define CRC_XOR_VALUE16          0

/* Implementation specific define, used as well for TABLE as for RUNTIME version */
#define  CRC_16_H1021_JUNK       8                  /* size of transmitted junks via of the data stream */
#define  CRC_16_H1021_JUNKREST   8                  /* rest (polynomial - junk) required */

/*
 **********************************************************************************************************************
 * TABLE Version
 **********************************************************************************************************************
 */
#define  CRC_16_TABLESIZE         256   /* CRC Table Sizes */
#define  CRC_16_TABLEMASK         0xFF  /* Implementation specific mask */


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
#define CRC_START_SEC_CONST_16
#include "Crc_MemMap.h"
extern const uint16 CRC_16_H1021_Tbl[];
#define CRC_STOP_SEC_CONST_16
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
extern uint16 Crc_CalculateCRC16(const uint8* Crc_DataPtr, uint32 Crc_Length, uint16 Crc_StartValue16,
                                 boolean Crc_IsFirstCall);
#define CRC_STOP_SEC_CODE
#include "Crc_MemMap.h"


/* CRC_16_H */
#endif
