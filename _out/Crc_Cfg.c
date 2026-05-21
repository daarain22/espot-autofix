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


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Crc.h"

/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
#define CRC_START_SEC_CONST_32
#include "Crc_MemMap.h"

/* Hardware mapping table : */
/* Index is the physical core number, table entry is the CRC hardware unit for each CRC variant */ 
const Crc_CoreEntryType_tst Crc_Core_2_CrcHWTable[3] =
{
    {
        /* physical Core_0 */
        HW_UNDEFINED, /* Crc8 */
        HW_UNDEFINED, /* Crc8h2f */
        HW_UNDEFINED, /* Crc16 */
        0            /* Crc32 */
    },

    {
        /* physical Core_1 */
        HW_UNDEFINED, /* Crc8 */
        HW_UNDEFINED, /* Crc8h2f */
        HW_UNDEFINED, /* Crc16 */
        HW_UNDEFINED  /* Crc32 */
    },

    {
        /* physical Core_2 */
        HW_UNDEFINED, /* Crc8 */
        HW_UNDEFINED, /* Crc8h2f */
        HW_UNDEFINED, /* Crc16 */
        1            /* Crc32 */
    }
};


#define CRC_STOP_SEC_CONST_32
#include "Crc_MemMap.h"

