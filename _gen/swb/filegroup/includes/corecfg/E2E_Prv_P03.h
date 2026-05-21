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

#ifndef E2E_PRV_P03_H
#define E2E_PRV_P03_H
/*
 **********************************************************************************************************************
 E2E PROFILE 3 LOCAL DEFINES
 **********************************************************************************************************************
*/

#define E2E_P03_MAXCOUNTER       14                       /* Maximum of the counters */
#define E2E_P03_MODCOUNTER      (E2E_P03_MAXCOUNTER + 1)  /* Modulo calculation of the counters */
#define E2E_P03_REPEATED         0
#define E2E_P03_OK               1

/*
 **********************************************************************************************************************
 Prototypes for private routines for the E2E library
 **********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P03CheckConfigType(const E2E_P03ConfigType * const Config_tp);
LOCAL_INLINE boolean E2E_Prv_P03CheckSenderStateType(const E2E_P03SenderStateType * const State_tp);
LOCAL_INLINE boolean E2E_Prv_P03CheckReceiverStateType(const E2E_P03ReceiverStateType * const State_tp);

/*
 **********************************************************************************************************************
 private routines for E2E library
 **********************************************************************************************************************
 */

 /**
 ***********************************************************************************************************************
 * E2E_Prv_P03CheckConfigType
 *
 * \brief Tests the input parameter E2E_P03ConfigType for correctness
 *
 * Description: Tests the input parameter E2E_P03ConfigType for correctness
 * - maximum of allowed delta counter
 * When at minimum on of the test fails, the function returns FALSE
 * The E2_P03Protect or E2E_P03Check function is interrupted and returns an error message.
 *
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
 * \param   E2E_P03ConfigType       *Config_tp  Pointer to the configuration structure of E2E profile P03
 * \return  boolean                             returns TRUE if the check is ok, otherwise returns FALSE
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P03CheckConfigType(const E2E_P03ConfigType * const Config_tp)
{
	return ((boolean) ( (Config_tp->MaxDeltaCounterInit <= E2E_P03_MAXCOUNTER) && (Config_tp->DataLength >= 24) ));
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_P03CheckSenderStateType
 *
 * \brief Tests the input parameter E2E_P03SenderStateType for correctness
 *
 * Description: Tests the input parameter E2E_P01SenderStateType for correctness
 * The counter values are in principle restricted to the range from 0 to E2E_P02_MAXCOUNTER
 * Restrictions:
 *   -
 *
 * Dependencies:
 *   -
 *
 * Resources:
 *   -
 *
 * \param   E2E_P03SenderStateType  *State_tp   Pointer to the sender status structure of of E2E profile P03
 * \return  boolean                             returns TRUE if the check is ok, otherwise returns FALSE
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P03CheckSenderStateType(const E2E_P03SenderStateType * const State_tp)
{
	return ((boolean) ((State_tp->Counter) <= E2E_P03_MAXCOUNTER));
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_P03CheckReceiverStateType
 *
 * \brief Tests the input parameter E2E_P03ReceiverStateType for correctness
 *
 * Description: Checks if all parameter of the structure E2E_Prv_P03CheckReceiverStateType are in the specified range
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
 * \param   E2E_P03REceiverStateType  *State_tp   Pointer to the sender status structure of of E2E profile P03
 * \return  boolean                               returns TRUE if the check is ok, otherwise returns FALSE
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P03CheckReceiverStateType(const E2E_P03ReceiverStateType * const State_tp)
{
	return ((boolean) ( ((State_tp->LastValidCounter) <= E2E_P03_MAXCOUNTER)
	                    && ((State_tp->MaxDeltaCounter) <= E2E_P03_MAXCOUNTER) ));
}

/* E2E_PRV_P03_H */
#endif
