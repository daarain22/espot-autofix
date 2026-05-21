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
#include "E2E_Prv_P01.h"

/**
 ***********************************************************************************************************************
 * E2E_P01Protect
 *
 * \brief End to end communication protection routine corresponding to the profile 1 specified by AUTOSAR
 *
 * Description:Protection function of E2E profile 1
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
 * \param   uint8                   *Data_pu8      Pointer to the Byte sequence within the Data to protect
 * \param   E2E_P01SenderStateType  *State_tp      Pointer to the sender status structure of of E2E profile P01
 * \param   E2E_P01ConfigType       *Config_tp     Pointer to the configuration structure of E2E profile P01
 * \return  Std_ReturnType                         Error Flags
 *
 ***********************************************************************************************************************
 */
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
Std_ReturnType E2E_P01Protect(const E2E_P01ConfigType * const Config_tp, E2E_P01SenderStateType *State_tp, uint8 *Data_pu8)
{
    Std_ReturnType error_en;
    uint8          crc_u8;

    /* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
    if((Config_tp == NULL_PTR) || (State_tp == NULL_PTR) || (Data_pu8 == NULL_PTR))
    {
        error_en = E2E_E_INPUTERR_NULL;
    }
    /* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
    else if(((E2E_Prv_P01CheckConfigType(Config_tp))     == FALSE) ||
            ((E2E_Prv_P01CheckSenderStateType(State_tp)) == FALSE) )
    {
        error_en = E2E_E_INPUTERR_WRONG;
    }
    else
    {
        /* initialise: internal error */
        error_en = E2E_E_INTERR;

        /* Increase of the counter in data with respect to the configured offset */
        E2E_Prv_P01WriteCounter(Config_tp, State_tp, Data_pu8);

        /* Calculate CRC over data using CRC-8-SAE J1850 (standard version of the CRC AUTOSAR library */
        crc_u8 = E2E_Prv_P01CalcCRC8(Config_tp, State_tp->Counter, Data_pu8);

        /* Write CRC into the specified region of data */
        /* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
        *(Data_pu8 + (Config_tp->CRCOffset / 8u)) = crc_u8;

        /* Increment the counter  */
        State_tp->Counter = (State_tp->Counter + 1u) % E2E_P01_MODCOUNTER;

        /* no error occurred */
        error_en = E2E_E_OK;
    }


    return(error_en);
}
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"


/**
 ***********************************************************************************************************************
 * E2E_P01Check
 *
 * \brief End to end communication check routine corresponding to the profile 1 specified by AUTOSAR
 *
 * Description: Check function of E2E profile 1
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
 * \param   uint8                   *Data_pu8      Pointer to the Bytesequence within the Data to protect
 * \param   E2E_P01ReceiverType     *State_tp      Pointer to the sender status structure of of E2E profile 1
 * \param   E2E_P01ConfigType       *Config_tp     Pointer to the configuration structure of E2E profile 1
 * \return  Std_ReturnType                         Error Flags
 *
 ***********************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"
Std_ReturnType E2E_P01Check(const E2E_P01ConfigType *const Config_tp, E2E_P01ReceiverStateType *State_tp, uint8 *Data_pu8)
{
    Std_ReturnType  error_en;
    uint8           recCounter_u8;     /* counter valuie received via data stream */
    uint8           deltaCounter_u8;   /* differnce between received counter and last valid received counter */
    uint8           recCrc_u8;         /* crc result received via data stream */
    uint8           crc_u8;            /* calculated crc result from data stream */


    /* check for NULL pointer */
    /* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
    if ((Config_tp == NULL_PTR) || (State_tp == NULL_PTR) || (Data_pu8 == NULL_PTR))
    {
        error_en = E2E_E_INPUTERR_NULL;
    }
    /* check for valid input range */
    /* MISRA RULE 12.4 VIOLATION: The exhaustive evaluation of the combined decision is not required */
    else if(((E2E_Prv_P01CheckConfigType(Config_tp))       == FALSE) ||
            ((E2E_Prv_P01CheckReceiverStateType(State_tp)) == FALSE))
    {
        error_en = E2E_E_INPUTERR_WRONG;
    }
    else
    {
        /* initialize internal error */
        error_en = E2E_E_INTERR;

        /* Increases State->MaxDeltaCounter until the maximum is reached */
        E2E_Prv_IncreaseCounter(&(State_tp->MaxDeltaCounter), E2E_P01_MAXCOUNTER);
        /* Check for new data available */
        if(State_tp->NewDataAvailable != FALSE)
        {
            /* Reads Counter in the data stream with respect to the configured CounterOffset */
            recCounter_u8 = E2E_Prv_P01ReadCounter(Config_tp, Data_pu8);

            /* Reads the crc result in the data stream with the configured CRCOffset */
            /* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
            recCrc_u8 = *(Data_pu8+(Config_tp->CRCOffset / 8u));

            /* Calculate the crc result of the data stream using CRC-8-SAE J1850 polynomial */
            crc_u8 = E2E_Prv_P01CalcCRC8(Config_tp, recCounter_u8, Data_pu8);

            /* Check for Correctness of CRC */
            if (crc_u8 == recCrc_u8)
            {
                /* Check for disposition of the receiver */
                if (State_tp->WaitForFirstData != FALSE)
                {
                    State_tp->WaitForFirstData = FALSE;
                    State_tp->MaxDeltaCounter  = Config_tp->MaxDeltaCounterInit;
                    State_tp->LastValidCounter = recCounter_u8;
                    State_tp->Status           = E2E_P01STATUS_INITIAL;
                }
                /* Receiver is ready to get Data */
                else
                {
                    /* Calculate DeltaCounter, respect the limitation to value 14 */
                    deltaCounter_u8 = E2E_Prv_MaxDeltaCounter(recCounter_u8, State_tp->LastValidCounter, E2E_P01_MODCOUNTER);

                    /* Repeated data */
                    if(deltaCounter_u8 == E2E_P01_REPEATED)
                    {
                        State_tp->Status = E2E_P01STATUS_REPEATED;
                    }

                    /* Correct data */
                    else if(deltaCounter_u8 == E2E_P01_OK)
                    {
                        State_tp->MaxDeltaCounter  = Config_tp->MaxDeltaCounterInit;
                        State_tp->LastValidCounter = recCounter_u8;
                        State_tp->LostData         = 0u;
                        State_tp->Status           = E2E_P01STATUS_OK;
                    }
                    else
                    {
                        /* Some data lost, but ok */
                        if (deltaCounter_u8 <= State_tp->MaxDeltaCounter)
                        {
                            State_tp->MaxDeltaCounter  = Config_tp->MaxDeltaCounterInit;
                            State_tp->LastValidCounter = recCounter_u8;
                            State_tp->LostData         = deltaCounter_u8 - 1u;
                            State_tp->Status           = E2E_P01STATUS_OKSOMELOST;
                        }

                        /* Wrong sequence or to many data lost */
                        else
                        {
                            State_tp->Status           = E2E_P01STATUS_WRONGSEQUENCE;
                        }
                    }
                }
            }
            /* CRC calculated over data is not identical to the Received CRC */
            else
            {
                State_tp->Status = E2E_P01STATUS_WRONGCRC;
            }
        }
        /* no new data available */
        else
        {
            State_tp->Status = E2E_P01STATUS_NONEWDATA;
        }

       /* no error occurred */
       error_en = E2E_E_OK;
   }


   return(error_en);
}
#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"
