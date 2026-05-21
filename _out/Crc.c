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
 ***********************************************************************************************************************
 * Crc common routines
 ***********************************************************************************************************************
 */

#define CRC_START_SEC_CODE
#include "Crc_MemMap.h"
void Crc_GetVersionInfo(Std_VersionInfoType * const VersionInfo)
{
     VersionInfo->vendorID         = ((uint16)CRC_VENDOR_ID);
     VersionInfo->moduleID         = ((uint16)CRC_MODULE_ID);
     VersionInfo->sw_major_version = ((uint8)CRC_SW_MAJOR_VERSION);
     VersionInfo->sw_minor_version = ((uint8)CRC_SW_MINOR_VERSION);
     VersionInfo->sw_patch_version = ((uint8)CRC_SW_PATCH_VERSION);
}
#define CRC_STOP_SEC_CODE
#include "Crc_MemMap.h"

