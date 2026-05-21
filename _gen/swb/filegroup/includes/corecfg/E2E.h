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

#ifndef E2E_H
#define E2E_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Std_Types.h"                  /* AUTOSAR standard type definitions */
#include "Crc.h"                        /* AR module Crc, used by E2E profile 1 and 2 */


#include "E2E_P01.h"                    /* E2E Profile 1, public interfaces */
#include "E2E_P02.h"                    /* E2E Profile 2, public interfaces */
#include "E2E_P03.h"                    /* E2E Profile 3, public interfaces */

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

/* Version information parameters */
#define E2E_VENDOR_ID                   6
#define E2E_MODULE_ID                   207
#define E2E_SW_MAJOR_VERSION            1
#define E2E_SW_MINOR_VERSION            0
#define E2E_SW_PATCH_VERSION            0
#define E2E_AR_RELEASE_MAJOR_VERSION    4
#define E2E_AR_RELEASE_MINOR_VERSION    0

/*
 * Revision of E2E
 */
#define E2E_AR_RELEASE_REVISION_VERSION  2

/* Error flags, used for the Std_ReturnType of the E2E routines */
#define E2E_E_INPUTERR_NULL             0x13
#define E2E_E_INPUTERR_WRONG            0x17
#define E2E_E_INTERR                    0x19
#define E2E_E_OK                        0x00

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
* Extern declarations
**********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
*/

/*
 *******************************************************************************************************************
 Elementary Protocol Routines
 *******************************************************************************************************************
*/

/*
 *******************************************************************************************************************
 E2E Wrapper for CRC8 SAE_J1850
 *******************************************************************************************************************
 */

#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
extern uint8 E2E_CRC8u8(uint8  E2E_Data_u8, uint8 E2E_StartValue_u8);
extern uint8 E2E_CRC8u8Array(const uint8*  E2E_DataPtr_pu8, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8);
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"


#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
extern uint8 E2E_CRC8u16(uint16 E2E_Data_u16, uint8 E2E_StartValue_u8);
extern uint8 E2E_CRC8u16Array(const uint16* E2E_DataPtr_pu16, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8);
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"


#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
extern uint8 E2E_CRC8u32(uint32 E2E_Data_u32, uint8 E2E_StartValue_u8);
extern uint8 E2E_CRC8u32Array(const uint32* E2E_DataPtr_pu32, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8);
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/*
 **********************************************************************************************************************
 E2E Wrapper for CRC8-H2F
 **********************************************************************************************************************
 */

#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
extern uint8 E2E_CRC8H2Fu8 (uint8  E2E_Data_u8, uint8 E2E_StartValue_u8);
extern uint8 E2E_CRC8H2Fu8Array(const uint8* E2E_DataPtr_pu8, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8);
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"


#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
extern uint8 E2E_CRC8H2Fu16(uint16 E2E_Data_u16, uint8 E2E_StartValue_u8);
extern uint8 E2E_CRC8H2Fu16Array(const uint16* E2E_DataPtr_pu16, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8);
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"


#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
extern uint8 E2E_CRC8H2Fu32(uint32 E2E_Data_u32, uint8 E2E_StartValue_u8);
extern uint8 E2E_CRC8H2Fu32Array(const uint32* E2E_DataPtr_pu32, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8);
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/*
 **********************************************************************************************************************
 Update Counter
 **********************************************************************************************************************
 */
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
extern uint8 E2E_UpdateCounter(uint8  Counter_u8);
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/*
 **********************************************************************************************************************
 Auxiliary functions
 **********************************************************************************************************************
 */
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
extern void E2E_GetVersionInfo(Std_VersionInfoType * VersionInfo_tp);
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/* E2E_H */
#endif
