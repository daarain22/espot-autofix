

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


#include "EcuM.h"

/**************************************************************************************************
Container Name    : From EcuM_PreCompileHash
Description       : Contains hash value generated at pre compile time
 ****************************************************************************************************/
#define ECUM_START_SEC_CONFIG_DATA_8
#include "EcuM_Cfg_MemMap.h"
CONST( uint8,  ECUM_CONST ) EcuM_Cfg_dataPreCompileHash_au8[ECUM_CFG_LENGTH_OF_HASH] =
{
        0xD4 , 0x1D , 0x8C , 0xD9 , 0x8F , 0x00 , 0xB2 , 0x04 , 0xE9 , 0x80 , 0x09 , 0x98 , 0xEC , 0xF8 , 0x42 , 0x7E
};
#define ECUM_STOP_SEC_CONFIG_DATA_8
#include "EcuM_Cfg_MemMap.h"
