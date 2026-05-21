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

#ifndef E2E_PRV_P02_H
#define E2E_PRV_P02_H

/*
 **********************************************************************************************************************
 E2E PROFILE 2 LOCAL DEFINES
 **********************************************************************************************************************
*/

#define E2E_P02_MAXDATALENGTH    336                         /* Maximum data stream length is 42 bytes */
#define E2E_P02_MAXCOUNTER       15                          /* Maximum counter value */
#define E2E_P02_MODCOUNTER       (E2E_P02_MAXCOUNTER + 1)    /* Modululo calcualtion of the counters */
#define E2E_P02_REPEATED         0
#define E2E_P02_OK               1

/*
 **********************************************************************************************************************
 Prototypes for private routines for the E2E library
 **********************************************************************************************************************
 */

LOCAL_INLINE boolean  E2E_Prv_P02CheckConfigType(const E2E_P02ConfigType * const Config_tp);
LOCAL_INLINE boolean  E2E_Prv_P02CheckSenderStateType(const E2E_P02SenderStateType * const State_tp);
LOCAL_INLINE boolean  E2E_Prv_P02CheckReceiverStateType(const E2E_P02ReceiverStateType * const State_tp);
LOCAL_INLINE uint8    E2E_Prv_P02CalcCRC8H2F(const E2E_P02ConfigType * const Config_tp, uint8 DataID_u8, uint8 * Data_pu8);

/*
 **********************************************************************************************************************
 private routines for CRC8 calculation
 **********************************************************************************************************************
 */

/**
 ***********************************************************************************************************************
 * E2E_Prv_P02CheckConfigType
 *
 * \brief Tests the input parameter E2E_P02ConfigType for correctness
 *
 * Description: Tests the input parameter E2E_P02ConfigType for correctness
 * The range of the variable is restricted by the E2E specification:
 * - maximum length of the data stream protected by the E2E library functions
 * - maximum of allowed delta counter
 * When at minimum on of the test fails, the function returns FALSE
 * The E2_P02Protect or E2E_P02Check function is interrupted and returns an error message.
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
 * \param   E2E_P02ConfigType       *Config_tp  Pointer to the configuration structure of E2E profile P02
 * \return  boolean                             returns TRUE if the check is ok, otherwise returns FALSE
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P02CheckConfigType(const E2E_P02ConfigType * const Config_tp)
{
	return ((boolean)( (Config_tp-> DataLength <= E2E_P02_MAXDATALENGTH)
	                    && (Config_tp->MaxDeltaCounterInit <= E2E_P02_MAXCOUNTER)
	                  ));
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_P02CheckSenderStateType
 *
 * \brief Tests the input parameter E2E_P02SenderStateType for correctness
 *
 * Description: Tests the input parameter E2E_P01SenderStateType for correctness
 * The counter values are in principle restricted to the range from 0 to E2E_P02_MAXCOUNTER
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
 * \param   E2E_P02SenderStateType  *State_tp   Pointer to the sender status structure of of E2E profile P02
 * \return  boolean                             returns TRUE if the check is ok, otherwise returns FALSE
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P02CheckSenderStateType(const E2E_P02SenderStateType * const State_tp)
{
	return ((boolean) ((State_tp->Counter) <= E2E_P02_MAXCOUNTER));
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_P02CheckReceiverStateType
 *
 * \brief Tests the input parameter E2E_P02ReceiverStateType for correctness
 *
 * Description: Tests the input parameter E2E_P01ReceiverStateType for correctness
 * The counter value are in principle restricted to the range from 0 to E2E_P02_MAXCOUNTER.
 * In case the functions returns a FALSE, the E2E_P02Check routine is interrupted.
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
 * \param   E2E_P02REceiverStateType  *State_tp   Pointer to the sender status structure of of E2E profile P02
 * \return  boolean                               returns TRUE if the check is ok, otherwise returns FALSE
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P02CheckReceiverStateType(const E2E_P02ReceiverStateType * const State_tp)
{
	return ((boolean) ((State_tp->MaxDeltaCounter) <= E2E_P02_MAXCOUNTER));
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_P02CalcCRC8H2F
 *
 * \brief private routine to calculate CRC-8H2F over the data stream and the DataID for profile 2 of E2E library
 *
 * Description:
 * private routine to calculate CRC-8H2F in profile 2 main routines of E2E library
 * CRC calculation is split in 2 parts: crc over the data stream and crc over the data ID
 * The crc byte itself is exclude from the crc calculation. It is the last byte of the data stream
 * It is required to compensate the rest manipulation from Crc_CalculateCRC8, thus the
 * temporary results have to be manipulated before their use as initial value for next part of crc calculation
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
 * \param   E2E_P02ConfigType      *Config_tp   Pointer to the configuration structure
 * \param   uint8                  *Data_pu8    Pointer to the Data to protect
 * \param   uint8                  DataID_u8    Data identifier
 * \return  uint8                               result of CRC-8H2F over Data and DataID
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE uint8 E2E_Prv_P02CalcCRC8H2F(const E2E_P02ConfigType * const Config_tp, uint8 DataID_u8, uint8 * Data_pu8)
{
	uint8  crc_u8;
	uint8  *ptr = Data_pu8;


	/* Calculate CRC over data exclusive the CRC byte, localised at the first byte */
	/* Length is DataLength, given in bits divided by the byte size minus the first byte for the CRC */
	/* Start is the second byte: byte[1] */
	/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
	ptr++;

	crc_u8 = Crc_CalculateCRC8H2F(ptr, ((Config_tp->DataLength / 8) - 1), ((uint8)E2E_MASK_BYTE), TRUE);

	/* Note: result of CRC division is inverted by the method Crc_CalcualteCRC8H2F */
	/* Next call of the CRC division starts with an additionally inverted CRC result */
	/* initial value of CRC division is the result of CRC division over data => re-inversion required: (CRC ^ 0xFF) */
	/* This is comparable to a data stream, where the data ID is succeeding the data stream without XOR operation */
	/* pointer to input: DataID_u8, length in bytes: 1, initial value: (CRC ^ 0xFF) */
	crc_u8 = Crc_CalculateCRC8H2F(&DataID_u8, 1 , crc_u8 , FALSE);


	return(crc_u8);
}

/* E2E_PRV_P02_H */
#endif
