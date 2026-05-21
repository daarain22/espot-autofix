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

#include "E2E.h"
#include "E2E_Prv.h"
#include "E2E_Prv_P03.h"

/**
 ***********************************************************************************************************************
 * E2E_P03Protect
 *
 * \brief End to end communication protection routine corresponding to the profile 3 specified by AUTOSAR
 *
 * Description:  Communication protection routine E2E profile 3 is optimized for the use of intra ECU communication.
 * The profile uses double complementary data of the application data, an explicit transmitted data ID and a counter .
 * First the counter of the configuration structure is copied into a predefined area of the data stream.
 * Next a complement of the application data is written in the successional area of the data stream.
 * Next the data Id is written in little endianness order in the successional area containing the complementary data.
 * At least the counter in the status structure is incremented, modulo 15.
 *
 * Restrictions:
 *   -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   uint8                   *Data_pu8      Pointer to the byte sequence within the Data to protect
 * \param   E2E_P03SenderStateType  *State_tp      Pointer to the sender status structure of of E2E profile P03
 * \param   E2E_P03ConfigType       *Config_tp     Pointer to the configuration structure of E2E profile P03
 * \return  Std_ReturnType                         Error Flags
 *
 ***********************************************************************************************************************
 */
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
Std_ReturnType E2E_P03Protect( const E2E_P03ConfigType * const Config_tp, E2E_P03SenderStateType *State_tp, uint8 * Data_pu8)
{
	Std_ReturnType error_en;
	uint16         i_u16;
	uint16         dataLengthBytes_u16;
	uint16         applicationDataLengthBytes_u16;


	/* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
	if((Config_tp == NULL_PTR) || (State_tp == NULL_PTR) || (Data_pu8 == NULL_PTR))
	{
		error_en = E2E_E_INPUTERR_NULL;
	}
	/* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
	else if(((E2E_Prv_P03CheckConfigType(Config_tp))     == FALSE) ||
			((E2E_Prv_P03CheckSenderStateType(State_tp)) == FALSE))
	{
		error_en = E2E_E_INPUTERR_WRONG;
	}
	else
	{
		/* Initialize internal error */
		error_en = E2E_E_INTERR;

		/* Calculate the DataLength in byte */
		dataLengthBytes_u16 = Config_tp->DataLength >> 3;

		/* Write the counter in the specified area of Data */
		/* MISRA RULE 17.4, 21.1 VIOLATION: Pointer arithmetic is NOT avoidable, dataLengtBytes >= 3 */
		*(Data_pu8 + (dataLengthBytes_u16 - 3)) = (State_tp->Counter & ((uint8)E2E_MASK_L_NIBBLE));

		/* Calculate the length of the application data area in bytes */
		applicationDataLengthBytes_u16 = (dataLengthBytes_u16 - 3u) >> 1;

		/* Write each byte of the application area in an inverse form in data */
		for (i_u16 = 0u; i_u16 < applicationDataLengthBytes_u16; i_u16++)
		{
			/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
			*(Data_pu8 + (applicationDataLengthBytes_u16 + i_u16)) = ((*(Data_pu8 + i_u16)) ^ ((uint8)E2E_MASK_BYTE));
		}

		/* Write the two bytes of the DataID in little endianness order in data, no inversion */
		/* Write the low byte first */
		/* MISRA RULE 17.4, 21.1 VIOLATION: Pointer arithmetic is NOT avoidable, dataLengtBytes >= 3 */
		*(Data_pu8 + (dataLengthBytes_u16 - 2)) = (uint8)(Config_tp->DataID & ((uint16)E2E_MASK_L_BYTE));
		/* Follow with the high byte */
		/* MISRA RULE 17.4, 21.1 VIOLATION: Pointer arithmetic is NOT avoidable, dataLengtBytes >= 3 */
		*(Data_pu8 + (dataLengthBytes_u16 - 1)) = (uint8)((Config_tp->DataID & ((uint16)E2E_MASK_H_BYTE)) >> 8);

		/* Increment the counter, maximum is 14 */
		State_tp->Counter = (State_tp->Counter + 1u) % E2E_P03_MODCOUNTER;

		/* no error occured */
		error_en = E2E_E_OK;
    }


	return(error_en);
}
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
 ***********************************************************************************************************************
 * E2E_P03Check
 *
 * \brief End to end communication check routine corresponding to the profile 1 specified by AUTOSAR
 *
 * Description:
 *
 * Restrictions:
 *   -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   uint8                   *Data_pu8      Pointer to the byte sequence within the Data to protect
 * \param   E2E_P03ReceiverType     *State_tp      Pointer to the sender status structure of of E2E profile 1
 * \param   E2E_P03ConfigType       *Config_tp     Pointer to the configuration structure of E2E profile 1
 * \return  Std_ReturnType                         Error Flags
 *
 ***********************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
Std_ReturnType E2E_P03Check(const E2E_P03ConfigType * const Config_tp, E2E_P03ReceiverStateType * State_tp, const uint8 * Data_pu8)
{
	Std_ReturnType    error_en;
	uint16            recDataID_u16;
	uint16            i_u16;
	uint16            dataLengthBytes_u16;
	uint16            applicationDataLengthBytes_u16;
	uint8             recCounter_u8;
	uint8             deltaCounter_u8;
	boolean           wrongInverse_b;


	/* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
	if((Config_tp == NULL_PTR) || (State_tp == NULL_PTR) || (Data_pu8 == NULL_PTR))
	{
		error_en = E2E_E_INPUTERR_NULL;
	}
	/* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
	else if(((E2E_Prv_P03CheckConfigType(Config_tp))       == FALSE) ||
			((E2E_Prv_P03CheckReceiverStateType(State_tp)) == FALSE))
	{
		error_en = E2E_E_INPUTERR_WRONG;
	}
	else
	{
		/* Initialize internal error */
		error_en = E2E_E_INTERR;
		/* Increases State_tp->MaxDeltaCounter until the maximum is reached */
		E2E_Prv_IncreaseCounter(&(State_tp->MaxDeltaCounter), E2E_P03_MAXCOUNTER);

		/* Check for new data available */
		if(State_tp->NewDataAvailable != FALSE)
		{
			/* Calculate the DataLength in byte */
			dataLengthBytes_u16 = Config_tp->DataLength >> 3;

			/* Read Counter in Data, use only the low nibble */
			/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
			recCounter_u8 = ((*(Data_pu8 + (dataLengthBytes_u16 -3)))  & ((uint8)E2E_MASK_L_NIBBLE));

			/* Calculate the application data length in bytes*/
			applicationDataLengthBytes_u16 = (dataLengthBytes_u16 - 3) >> 1;

			/* Initialise: Data are correct */
			wrongInverse_b = FALSE;

			/* Verify: Each byte of the applicable data is given as an inverse in data */

			for (i_u16 = 0; i_u16 < applicationDataLengthBytes_u16; i_u16++)
			{
				/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
				if(*(Data_pu8 + (applicationDataLengthBytes_u16 + i_u16)) != ((*(Data_pu8 + i_u16)) ^ ((uint8)E2E_MASK_BYTE)))
				{
					wrongInverse_b = TRUE;
					break;
				}
			}

			/* Verify: DataID is correct */
			/* MISRA RULE 17.4, 21.1 VIOLATION: Pointer arithmetic is NOT avoidable, dataLengtBytes >= 3 */
			recDataID_u16   = *(Data_pu8 + (dataLengthBytes_u16 - 1));
			recDataID_u16 <<= 8;

			/* MISRA RULE 17.4, 21.1 VIOLATION: Pointer arithmetic is NOT avoidable, dataLengtBytes >= 3 */
			recDataID_u16  += *(Data_pu8 + (dataLengthBytes_u16 - 2));

			/* All data are correct: DataID and application Data */
			if ((recDataID_u16 == Config_tp->DataID) && (wrongInverse_b == FALSE))
			{
				/* Check for initial state = first data */
				if (State_tp->WaitForFirstData != FALSE)
				{
					State_tp->WaitForFirstData = FALSE;
					State_tp->MaxDeltaCounter  = Config_tp->MaxDeltaCounterInit;
					State_tp->LastValidCounter = recCounter_u8;
					State_tp->Status           = E2E_P03STATUS_INITIAL;
				}
				/* Receiver is ready to get Data: State_tp->WaitForFirstData == FALSE */
				else
				{
					/* Calculate DeltaCounter, respect the limitation to value 14 */
					deltaCounter_u8 = E2E_Prv_MaxDeltaCounter(recCounter_u8, State_tp->LastValidCounter, E2E_P03_MODCOUNTER);

					/* Repeated data */
				    if (deltaCounter_u8 == E2E_P03_REPEATED)
					{
						State_tp->Status = E2E_P03STATUS_REPEATED;
					}
					/* Correct data */
					else if (deltaCounter_u8 == E2E_P03_OK)
					{
						State_tp->MaxDeltaCounter  = Config_tp->MaxDeltaCounterInit;
						State_tp->LastValidCounter = recCounter_u8;
						State_tp->LostData         = 0u;
						State_tp->Status           = E2E_P03STATUS_OK;
					}
					/* deltaCounter_u8 > 1 */
					else
					{
						/* Some data lost, but ok */
					    if ( deltaCounter_u8 <= State_tp->MaxDeltaCounter)
						{
							State_tp->MaxDeltaCounter  = Config_tp->MaxDeltaCounterInit;
							State_tp->LastValidCounter = recCounter_u8;
							State_tp->LostData         = deltaCounter_u8 - 1u;
							State_tp->Status           = E2E_P03STATUS_OKSOMELOST;
						}
						/* Wrong sequence or to many data lost:
						(deltaCounter_u8 > State_tp->MaxDeltaCounter)*/
						else
						{
							State_tp->Status           = E2E_P03STATUS_WRONGSEQUENCE;
						}
					}
				}
			}
			/* Data or DataId is not correct */
			else
			{
				State_tp->Status = E2E_P03STATUS_WRONGDATA;
			}
		}
		/* no new data available */
		else
		{
			State_tp->Status = E2E_P03STATUS_NONEWDATA;
		}

		/* no error occurred */
		error_en = E2E_E_OK;
	}


	return(error_en);
}
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"
