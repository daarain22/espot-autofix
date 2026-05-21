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
#include "E2E_Prv_P02.h"

/**
 ***********************************************************************************************************************
 * E2E_P02Protect
 *
 * \brief End to end communication protection routine corresponding to the profile 2 specified by AUTOSAR
 *
 * Description:Protection function of E2E profile 2
 * - Checks the pointer of the input variables
 * - Checks the range of the input variables
 * - Writes the current counter value (message sequence number) into the data stream
 * - Calculates a crc over the data stream to protect and writes the result into the data stream
 * - Updates the counter of the sender for the next message to send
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
 * \param   uint8                   *Data_pu8   Pointer to the byte sequence within the Data to protect
 * \param   E2E_P02SenderStateType  *State_tp      Pointer to the sender status structure of of E2E profile P02
 * \param   E2E_P02ConfigType       *Config_tp     Pointer to the configuration structure of E2E profile P02
 * \return  Std_ReturnType                      Error Flags
 *
 ***********************************************************************************************************************
 */
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
Std_ReturnType E2E_P02Protect(const E2E_P02ConfigType * const Config_tp, E2E_P02SenderStateType *State_tp, uint8 *Data_pu8)
{
	Std_ReturnType error_en;


	/* Check for NULL pointer */
	/* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
	if ((Config_tp == NULL_PTR) || (State_tp == NULL_PTR) || (Data_pu8 == NULL_PTR))
	{
		error_en = E2E_E_INPUTERR_NULL;
	}
	/* Check for range of input variables */
	/* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
	else if(((E2E_Prv_P02CheckConfigType(Config_tp))     == FALSE) ||
			((E2E_Prv_P02CheckSenderStateType(State_tp)) == FALSE) )
	{
		error_en = E2E_E_INPUTERR_WRONG;
	}
	else
	{
		/* Initialize internal error */
		error_en  = E2E_E_INTERR;

		/* Increments the sender status counter for the next message to send */
		State_tp->Counter = (State_tp->Counter + 1u) % E2E_P02_MODCOUNTER;

		/* Write counter in the specified area of Data */
		/* new counter  = saved high nibble and actualised low nibble */
		/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
		*(Data_pu8 + 1) = ((*(Data_pu8 + 1)) & ((uint8)E2E_MASK_H_NIBBLE)) | (State_tp->Counter & ((uint8)E2E_MASK_L_NIBBLE));

		/* Calculate CRC over data and DataID using CRC-8-H2F and write CRC in the specified region of data */
		*Data_pu8 = E2E_Prv_P02CalcCRC8H2F(Config_tp, Config_tp->DataIDList[State_tp->Counter], Data_pu8);

		/* no error occurred */
		error_en = E2E_E_OK;
	}


	return(error_en);
}
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
 ***********************************************************************************************************************
 * E2E_P02Check
 *
 * \brief End to end communication check routine corresponding to the profile 2 specified by AUTOSAR
 *
 * Description: Check function of E2E profile 2
 * - Checks the pointer of the input values for NULL,
 * - Checks the range of the input values
 *   These two first check lead to a interrupt of the check routine when the result is FALSE.
 *   Otherwise the next checks are performed:
 * - Calculates the tolerable maximum loss of messages
 * - Gets the current Counter from the data stream
 * - Gets the crc result, calculated by the protect function from the data stream
 * - Calculates the crc result of the received data stream and compares it with the received crc result
 * - Checks the disposition of the receiver
 * - Checks the correctness of the received data stream
 * - Checks the sequence of the received message
 * - Evaluates the status of the receiver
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
 * \param   uint8                   *Data_pu8       Pointer to the byte sequence within the Data to protect
 * \param   E2E_P02ReceiverType     *State_tp      Pointer to the sender status structure of of E2E profile 1
 * \param   E2E_P02ConfigType       *Config_tp     Pointer to the configuration structure of E2E profile 1
 * \return  Std_ReturnType                      Error Flags
 *
 ***********************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
Std_ReturnType E2E_P02Check(const E2E_P02ConfigType * const Config_tp, E2E_P02ReceiverStateType *State_tp, uint8 *Data_pu8)
{
	Std_ReturnType error_en;
	uint8          recCounter_u8;
	uint8          deltaCounter_u8;
	uint8          crc_u8;


	/* Check for NULL pointer */
	/* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
	if ((Config_tp == NULL_PTR) || (State_tp == NULL_PTR) || (Data_pu8 == NULL_PTR))
	{
		error_en = E2E_E_INPUTERR_NULL;
	}
	/* Check for range of input data */
	/* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
	else if((E2E_Prv_P02CheckConfigType(Config_tp)       == FALSE) ||
			(E2E_Prv_P02CheckReceiverStateType(State_tp) == FALSE) )
	{
		error_en = E2E_E_INPUTERR_WRONG;
	}
	else
	{
		/* Initialize internal error */
    	error_en = E2E_E_INTERR;

		/* Increases State_tp->MaxDeltaCounter until the maximum is reached */
		E2E_Prv_IncreaseCounter(&(State_tp->MaxDeltaCounter), E2E_P02_MAXCOUNTER);
		/* Check for new data available */
		if(State_tp->NewDataAvailable != FALSE)
		{
			/* Read Counter in Data, second byte, low nibble */
			/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
			recCounter_u8  = ((*(Data_pu8 + 1))  &  ((uint8)E2E_MASK_L_NIBBLE));

			/* Calculate crc over data stream and DataID */
			crc_u8 = E2E_Prv_P02CalcCRC8H2F(Config_tp, Config_tp->DataIDList[recCounter_u8], Data_pu8);

			/* Check for correctness of crc transmitted with the byte*/
			if (crc_u8 != *Data_pu8)
			{
				State_tp->Status = E2E_P02STATUS_WRONGCRC;
			}
			else
			{
				/* Check for disposition of the receiver */
				if (State_tp->WaitForFirstData != FALSE)
				{
					State_tp->WaitForFirstData = FALSE;
					State_tp->MaxDeltaCounter  = Config_tp->MaxDeltaCounterInit;
					State_tp->LastValidCounter = recCounter_u8;
					State_tp->Status           = E2E_P02STATUS_INITIAL;
				}
				/* Receiver is ready to get Data */
				else
				{
					/* Calculate DeltaCounter, respect the limitation to value 15 */
					deltaCounter_u8 = E2E_Prv_MaxDeltaCounter(recCounter_u8, State_tp->LastValidCounter, E2E_P02_MODCOUNTER);

					/* Repeated data */
					if (deltaCounter_u8 == E2E_P02_REPEATED)
					{
					    State_tp->Status = E2E_P02STATUS_REPEATED;
				    }

					/* Correct data */
					else if (deltaCounter_u8 == E2E_P02_OK)
					{
						State_tp->MaxDeltaCounter  = Config_tp->MaxDeltaCounterInit;
						State_tp->LastValidCounter = recCounter_u8;
						State_tp->LostData         = 0u;
						State_tp->Status           = E2E_P02STATUS_OK;
					}
					else /* DeltaCounter > 1 */
					{
						/* Some data lost, but ok */
						if (deltaCounter_u8 <= State_tp->MaxDeltaCounter)
						{
							State_tp->MaxDeltaCounter  = Config_tp->MaxDeltaCounterInit;
							State_tp->LastValidCounter = recCounter_u8;
							State_tp->LostData         = deltaCounter_u8 - 1u;
							State_tp->Status           = E2E_P02STATUS_OKSOMELOST;
						}
						/* Wrong sequence or to many data lost */
						else
						{
							State_tp->Status           = E2E_P02STATUS_WRONGSEQUENCE;
						}
					}
				}
			}
		}
		/* no new data available */
		else
		{
			State_tp->Status = E2E_P02STATUS_NONEWDATA;
		}
		/* no error occurred */
		error_en = E2E_E_OK;
	}


	return(error_en);
}
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"
