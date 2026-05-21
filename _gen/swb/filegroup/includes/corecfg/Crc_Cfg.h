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


#ifndef CRC_CFG_H
#define CRC_CFG_H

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

/*
 * CRC modes
 */

#define CRC_8_H2F_TABLE 0
#define CRC_8_H2F_RUNTIME 1
#define CRC_8_H2F_HARDWARE 2

#define CRC_8_H2F_MODE      CRC_8H2F_TABLE

#define CRC_8_TABLE 0
#define CRC_8_RUNTIME 1
#define CRC_8_HARDWARE 2

#define CRC_8_MODE          CRC_8_TABLE

#define CRC_16_TABLE 0
#define CRC_16_RUNTIME 1
#define CRC_16_HARDWARE 2

#define CRC_16_MODE         CRC_16_TABLE

#define CRC_32_TABLE 0
#define CRC_32_RUNTIME 1
#define CRC_32_HARDWARE 2

#define CRC_32_MODE         CRC_32_HARDWARE

/*
 * Defines for supported hardware (only used if CRC calculation method HARDWARE is selected)
 */
#define CRC_HW_RH850_R1X        0
#define CRC_HW_RH850_P1X        0
#define CRC_SUPPORTED_HW_IFX    1
#define CRC_SUPPORTED_HW_JDP    0
#define CRC_SUPPORT_REFL_HW_JDP 0

/*
 * Revision of CRC
 */
#define CRC_AR_RELEASE_REVISION_VERSION  2

/*
 * Define for hardware mapping table
 */
#define HW_UNDEFINED  0xFF

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
typedef struct
{
    const uint8 Crc8_HW;
    const uint8 Crc8H2F_HW;
    const uint8 Crc16_HW;
    const uint8 Crc32_HW;
} Crc_CoreEntryType_tst;


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define CRC_START_SEC_CONST_32
#include "Crc_MemMap.h"
extern const Crc_CoreEntryType_tst Crc_Core_2_CrcHWTable[];
#define CRC_STOP_SEC_CONST_32
#include "Crc_MemMap.h"

/* CRC_CFG_H */
#endif

