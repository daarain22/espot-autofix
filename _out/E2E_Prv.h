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

#ifndef E2E_PRV_H
#define E2E_PRV_H

/*
 **********************************************************************************************************************
 E2E LOCAL DEFINES
 **********************************************************************************************************************
*/

#define E2E_MODCOUNTER 15

/* Masks required in uint8 context */
#define E2E_MASK_BYTE       0xFF    // Used in Profiles E2E_P01 and E2E_P02, E2E_Helpers
#define E2E_MASK_L_NIBBLE   0x0F    // Used in Profiles E2E_P01, E2E_P02 and E2E_P03
#define E2E_MASK_H_NIBBLE   0xF0    // Used in Profiles E2E_P01 and E2E_P02

/* Masks required in uint16 context */
#define E2E_MASK_WORD       0xFFFF  // Currently not required
#define E2E_MASK_L_BYTE     0x00FF  // Profile E2E_P03
#define E2E_MASK_H_BYTE     0xFF00  // Currently not required

/*
 **********************************************************************************************************************
 Prototypes for private routines for the E2E library
 **********************************************************************************************************************
 */
/* Used in Profile E2E_P01: */
LOCAL_INLINE boolean  E2E_Prv_FloorBool(uint16 * const result_pu16, uint16 dividend_u16, uint16 divisor_u16);

/* Used in Profiles E2E_P01, E2E_P02 and E2E_P03 */
LOCAL_INLINE boolean E2E_Prv_CheckSyncCounter(uint8 *const SyncCounter_pu8, uint8 *const RPCounter_pu8,
                                              uint8 SyncInit_u8, uint8 RPLimit_u8);
LOCAL_INLINE uint8 E2E_Prv_MaxDeltaCounter(uint8 ReceivedCounter_u8, uint8 LastValidCounter_u8, uint8 ModCounter_u8);
LOCAL_INLINE void  E2E_Prv_IncreaseCounter(uint8 * const Counter_pu8, uint8 Limit_u8);

 /*
 **********************************************************************************************************************
 private routines for CRC8 calculation
 **********************************************************************************************************************
 */

/**
***********************************************************************************************************************
 * E2E_Prv_FloorBool
 *
 * \brief Rest Detection of a Modulo Division
 *
 * Description: private function for E2E library routines.
 *              Service realises a floor division and stores the result via pointer.
 *              Service returns TRUE when the division is without Rest.
 *              Service returns FALSE when the division is without Rest.
 *
 * Restrictions: divisor has to be greater than zero (no zero divisor protection)
 *   -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   uint16       dividend_u16     Dividend
 * \param   uint8        divisor_u16      Divisor
 * \param   uint8 *const result_pu16      Floor division
 * \return  bool                          TRUE: The floor division is without rest
 *                                        FALSE: The floor division is with rest
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_FloorBool(uint16 *const result_pu16, uint16 dividend_u16, uint16 divisor_u16)
{
	*result_pu16 = dividend_u16 / divisor_u16;


	return (((*result_pu16) * divisor_u16) == dividend_u16);
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_CheckSyncCounter
 *
 * \brief Checks if synchronization of sender and receiver is running
 *
 * Description: private function for E2E library routines.
 *              If a maximum of repeated messages is reached the following messages synchronizes the connection.
 *              The synchronization counter is initialized with the maximum and decreased until enough messages
 *              are received.
 *
 * Restrictions:
 *   -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 * \param   uint8   const* SyncCounter_pu8  constant pointer to the synchronization counter
 * \param   uint8   const* RPCounter_pu8    constant pointer to the counter defining the maximal repeated messages
 * \param   uint8   SynInit_u8              initialization value for synchronization counter
 * \param   uint8   RPLimit_u8              Limit of the repeated messages
 * \return  boolean                         TRUE: synchronization is running
 *                                          FALSE: no synchronization necessary or enough sync messages are received
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_CheckSyncCounter(uint8* const SyncCounter_pu8, uint8* const RPCounter_pu8,
                                              uint8 SyncInit_u8, uint8 RPLimit_u8)
{
    boolean sync_b = FALSE;

    if (*RPCounter_pu8 <= RPLimit_u8)
    {
        if (*SyncCounter_pu8 > 0)
        {
            /* synchronization is running */
            (*SyncCounter_pu8)--;
            sync_b = TRUE;
        }
    }
    else
    {
        /* start synchronization */
        *SyncCounter_pu8 = SyncInit_u8;
        sync_b = TRUE;
    }

    /* reset repetition counter */
    *RPCounter_pu8 = 0;


    return(sync_b);
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_IncreaseCounter
 *
 * \brief Increases Calculates the maximum of counter with respect to a limit
 *
 * Description: private function for E2E library routines.
 *              Service increases the counter until a maximum is reached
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
 * \param   uint8   const* Counter_pu8  constant pointer to the counter
 * \param   uint8   Limit_u8            Limit of the counter
 * \return  void
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE void E2E_Prv_IncreaseCounter(uint8 *const Counter_pu8, uint8 Limit_u8)
{
	if (*Counter_pu8 < Limit_u8)
	{
		 *Counter_pu8 += 1;
	}
	else
	{
		*Counter_pu8 = Limit_u8;
	}
}

/**
 *******************************************************************************************************************
 * E2E_Prv_MaxDeltaCounter
 *
 * \brief       Calculates the deltaCounter as difference between ReceivedCounter and LastValidCounter.
 *              deltaCounter is restricted to the values [0, ModCounter-1]
 *
 * Description: private function for E2E library routines.
 *              Service calculates the Delta of two counter and limits the result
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
 * \param   uint8   ReceivedCounter_u8    New Counter
 * \param   uint8   LastValidCounter_u8   Old valid Counter
 * \param   uint8   ModCounter_u8         Border of the counter. Counter maximally can reach ModCounter -1.
 *                                        ModCounter is the maximum of deltaCounter plus 1. It's implemented
 *                                        correspondent to the modulo division of the counter values in the
 *                                        E2E_P<Profile-Number> with the defines
 *                                        E2E_P<Profile-Number>_ModCounter = (E2E_P<Profile-Number>_MaxCounter + 1).
 * \return  uint8   deltaCounter_u8       Difference of two Counters with respect to a limit
 *
 *******************************************************************************************************************
 */

LOCAL_INLINE uint8 E2E_Prv_MaxDeltaCounter(uint8 ReceivedCounter_u8, uint8 LastValidCounter_u8, uint8 ModCounter_u8)
{
	uint8 deltaCounter_u8;


	/* Calculate the Delta of the two Counter, respect the limitation */
	if (ReceivedCounter_u8 >= LastValidCounter_u8)
	{
		deltaCounter_u8 =  (ReceivedCounter_u8 - LastValidCounter_u8);
	}
	else
	{
		deltaCounter_u8 =  (ReceivedCounter_u8 + (ModCounter_u8 - LastValidCounter_u8));
	}


	return(deltaCounter_u8);
}

/* E2E_PRV_H */
#endif
