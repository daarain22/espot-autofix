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

#ifndef E2E_P03_H
#define E2E_P03_H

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
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

typedef enum
{
	E2E_P03STATUS_NONEWDATA     = 0x1,
	E2E_P03STATUS_WRONGDATA     = 0x2,
	E2E_P03STATUS_INITIAL       = 0x4,
	E2E_P03STATUS_REPEATED      = 0x8,
	E2E_P03STATUS_OK            = 0x10,
	E2E_P03STATUS_OKSOMELOST    = 0x20,
	E2E_P03STATUS_WRONGSEQUENCE = 0x40
} E2E_P03ReceiverStatusType;

typedef struct
{
	uint16            DataLength;
	uint16            DataID;
	uint8             MaxDeltaCounterInit;
} E2E_P03ConfigType;

typedef struct
{
	uint8             Counter;
} E2E_P03SenderStateType;

typedef struct
{
	uint8                     LastValidCounter;
	uint8                     MaxDeltaCounter;
	boolean                   WaitForFirstData;
	boolean                   NewDataAvailable;
	uint8                     LostData;
	E2E_P03ReceiverStatusType Status;
} E2E_P03ReceiverStateType;

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * External declarations
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
*/

#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

extern Std_ReturnType E2E_P03Protect(const E2E_P03ConfigType * const Config_tp, E2E_P03SenderStateType *State_tp,
									 uint8 * Data_pu8);
extern Std_ReturnType E2E_P03Check(const E2E_P03ConfigType * const Config_tp, E2E_P03ReceiverStateType *State_tp,
								   const uint8 * Data_pu8);

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/* E2E_P03_H */
#endif
