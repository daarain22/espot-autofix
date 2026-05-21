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

#ifndef E2E_PRV_P01_H
#define E2E_PRV_P01_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Defines
 **********************************************************************************************************************
 */

#define E2E_P01_MAXDATALENGTH 240   /* 30 Bytes Maximum */

/*
   Note, definition here is different from specification,
   here: E2E_P01_CRCOFFSET = 4 and   E2E_P01_COUNTEROFFSET = 8
   spec: E2E_P01_CRCOFFSET = 8 and   E2E_P01_COUNTEROFFSET = 4
   this seams to be an specification error as:
   counter variable is a nibble and CRC variable is a byte
   => RFC is requested
*/

#define E2E_P01_CRCOFFSET      8
#define E2E_P01_COUNTEROFFSET  4
#define E2E_P01_MAXCOUNTER     14
#define E2E_P01_MODCOUNTER     (E2E_P01_MAXCOUNTER + 1)
#define E2E_P01_REPEATED       0
#define E2E_P01_OK             1

/*
 **********************************************************************************************************************
 Prototypes for private routines for the E2E library
 **********************************************************************************************************************
 */

LOCAL_INLINE boolean   E2E_Prv_P01CheckConfigType(const E2E_P01ConfigType * const Config_tp);
LOCAL_INLINE boolean   E2E_Prv_P01CheckSenderStateType(const E2E_P01SenderStateType * const State_tp);
LOCAL_INLINE boolean   E2E_Prv_P01CheckReceiverStateType(const E2E_P01ReceiverStateType * const State_tp);
LOCAL_INLINE void      E2E_Prv_P01WriteCounter(const E2E_P01ConfigType * const Config_tp,
											   const E2E_P01SenderStateType * const State_tp, uint8 * Data_pu8);
LOCAL_INLINE uint8     E2E_Prv_P01ReadCounter(const E2E_P01ConfigType * const Config_tp, const uint8 * const Data_pu8);
LOCAL_INLINE uint8     E2E_Prv_P01CalcCRC8(const E2E_P01ConfigType * const Config_tp, uint8 Counter_u8, uint8 * Data_pu8);

/*
 **********************************************************************************************************************
 Private routines for CRC8 calculation
 **********************************************************************************************************************
 */

 /**
 ***********************************************************************************************************************
 * E2E_Prv_P01CheckConfigType
 *
 * \brief Tests the input parameter E2E_P01ConfigType for correctness
 *
 * Description: Tests the input parameter E2E_P01ConfigType for correctness
 * The range of the variable is restricted by the E2E specification:
 * - maximum length of the data stream protected by the E2E library functions
 * - maximum number of messages
 * - byte alignment for the data stream length
 * - nibble alignment for the counter positions
 * - byte alignment for the crc result position
 * - crc byte is inside the data stream
 * - counter nibble is inside the data stream
 * When at minimum on of the test fails, the function returns FALSE
 * The E2_P01Protect or E2E_P01Check function is interrupted and returns an error message.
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
 * \param   E2E_P01ConfigType       *Config_tp  Pointer to the configuration structure of E2E profile P01
 * \return  boolean                             returns TRUE if the check is ok, otherwise returns FALSE
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P01CheckConfigType(const E2E_P01ConfigType * const Config_tp)
{
	boolean check_b = TRUE;


	if(
		  (Config_tp->DataLength > E2E_P01_MAXDATALENGTH) ||
		  (Config_tp->MaxDeltaCounterInit > E2E_P01_MAXCOUNTER) ||
		  ((Config_tp->DataLength % 8 ) != 0) ||
		  ((Config_tp->CRCOffset % E2E_P01_CRCOFFSET) != 0)  ||
		  ((Config_tp->CounterOffset % E2E_P01_COUNTEROFFSET) != 0) ||
		  ((Config_tp->CounterOffset / 8) == (Config_tp->CRCOffset / 8)) ||
		  ((Config_tp->DataLength / 8) < ((Config_tp->CRCOffset / 8) + 1)) ||
          ((Config_tp->DataLength / 8) < ((Config_tp->CounterOffset / 8) + 1))
	   )
	{
		check_b = FALSE;
	}


	return (check_b);
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_P01CheckSenderStateType
 *
 * \brief Tests the input parameter E2E_P01SenderStateType for correctness
 *
 * Description: Tests the input parameter E2E_P01SenderStateType for correctness
 * The counter values are in principle restricted to the range from 0 to 14, also no counter value is
 * bigger than 14. In case the function returns a FALSe, the E2E profile 1 check routine is interrupted and returns
 * an error message.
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
 * \param   E2E_P01SenderStateType  *State_tp   Pointer to the sender status structure of of E2E profile P01
 * \return  boolean                             returns TRUE if the check is ok, otherwise returns FALSE
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P01CheckSenderStateType(const E2E_P01SenderStateType * const State_tp)
{
	 return ((boolean) ((State_tp->Counter) <= E2E_P01_MAXCOUNTER));
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_P01CheckReceiverStateType
 *
 * \brief Tests the input parameter E2E_P01ReceiverStateType for correctness
 *
 * Description: Tests the input parameter E2E_P01ReceiverStateType for correctness
 * The counter value are in principle restricted to the range from 0 to E2E_P01_MAXCOUNTER.
 * In case the function returns a FALSe, the E2E profile 1 check routine is interrupted and returns
 * an error message.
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
 * \param   E2E_P01REceiverStateType  *State_tp      Pointer to the sender status structure of of E2E profile P01
 * \return  boolean                                  returns TRUE if the check is ok, otherwise returns FALSE
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE boolean E2E_Prv_P01CheckReceiverStateType(const E2E_P01ReceiverStateType * const State_tp)
{
	 return ((boolean) ((State_tp->MaxDeltaCounter) <= E2E_P01_MAXCOUNTER));
}


/**
 ***********************************************************************************************************************
 * E2E_Prv_P01WriteCounter
 *
 * \brief Writes the counter value into the protected data stream
 *
 * Description:
 * Writes the counter value into the data stream. The position is given by the value of the CounterOsset.
 * The CounterOffset is given in bits. The Counter is a nibble in the data stream and is in the value from 0 to 14.
 * Value 15 is an error value.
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
 * \param   E2E_P01SenderStateType  *State_tp      Pointer to the sender status structure of of E2E profile P01
 * \param   E2E_P01ConfigType       *Config_tp     Pointer to the configuration structure of E2E profile P01
 * \return  void
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE void  E2E_Prv_P01WriteCounter(const E2E_P01ConfigType * const Config_tp,
										   const E2E_P01SenderStateType * const State_tp, uint8 * Data_pu8)
{
	uint16 byteOffset_u16;


	/*  Look for the configured Counter Offset */
	if(E2E_Prv_FloorBool(&byteOffset_u16, Config_tp->CounterOffset, 8))
	{
		/* Write counter into the low nibble of the specified region of data */
		/* new counter  = saved high nibble and actualised low nibble */
		/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
		*(Data_pu8 + byteOffset_u16) = ((*(Data_pu8 + byteOffset_u16)) & ((uint8)E2E_MASK_H_NIBBLE)) |
		                               (State_tp->Counter & ((uint8)E2E_MASK_L_NIBBLE));
	}
	else
	{
		/* Write counter into the high nibble of the specified region of data */
		/* new counter  = saved low nibble and actualised high nibble */
		/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
		*(Data_pu8 + byteOffset_u16) = ((*(Data_pu8 + byteOffset_u16)) & ((uint8)E2E_MASK_L_NIBBLE)) |
								       ((State_tp->Counter << 4) & ((uint8)E2E_MASK_H_NIBBLE));
	}
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_P01ReadCounter
 *
 * \brief Reads the in counter value, transmitted with the data stream
 *
 * Description:
 * Reads the in counter value, transmitted with the data data stream
 * position of the counter is hold in the configuration structure.
 * The position is given in bits. The function returns the counter as an uint8 value.
 * The received counter is a nibble in the counter. The functions cancels the unused nibble of the counter byte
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
 * \param   uint8                   *Data_pu8   Pointer to the data stream, a uint 8 array
 * \param   E2E_P01ConfigType       *Config_tp  Pointer to the configuration structure of E2E profile P01
 * \return  uint8                               Received counter, part of the data stream
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE uint8 E2E_Prv_P01ReadCounter(const E2E_P01ConfigType * const Config_tp, const uint8 * const Data_pu8)
{
	uint8  recCounter_u8;    /* received counter */
	uint16 byteOffset_u16;   /* byte offset calculated from bit offset */

	 /*  Look for the configured Counter Offset */
	 if(E2E_Prv_FloorBool(&byteOffset_u16, Config_tp->CounterOffset, 8))
	 {
		/* Read counter from the low nibble of the specified region of data */
		/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
		recCounter_u8 = (((*(Data_pu8 + byteOffset_u16))) & ((uint8)E2E_MASK_L_NIBBLE));
	 }
	 else
	 {
		/* Read counter from the high nibble of the specified region of data */
		/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
		recCounter_u8 = ((((*(Data_pu8 + byteOffset_u16))) & ((uint8)E2E_MASK_H_NIBBLE)) >> 4);
	 }


	 return(recCounter_u8);
}

/**
 ***********************************************************************************************************************
 * E2E_Prv_P01CalcCRC8
 *
 * \brief private routine to calculate CRC-8 SAE J1850 rest profile 1 of E2E library
 *
 * Description:
 * private routine to calculate CRC-8 SAE J1850 in profile 1 main routines of E2E library
 * CRC calculation is split in 3 parts: DataID from Configuration structure, part of Data before and past CRC-byte.
 * The crc byte itself is exclude from the crc calculation.
 * It is required to compensate the rest manipulation from Crc_CalculateCRC8, thus the
 * temporary results have to be manipulated before their use as initial value for next part of crc calculation
 * Past crc calculation over DataId, the crc over the data stream is performed. It is done in two steps:
 * Step 1 before the crc byte:  starts at byte [0] and ends at byte[(CRCOffset/8)-1].
 * The length of the first part of the stream is (CRCOffset/8)
 * Step 2 past the crc byte: starts at byte[(CRCOffset/8)+ 1] and end at byte[datalength/8]
 * The length is of the second part is (datalength - CRCOffset - 8)/8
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
 * \param   E2E_P01ConfigType      *Config_tp   Pointer to the configuration structure
 * \param   uint8                  Counter_u8   Status variable
 * \param   uint8                  *Data_pu8    Pointer to the Data to protect
 * \return  uint8                               result of CRC-8 SAE J1850 over DataId and Data
 *
 ***********************************************************************************************************************
 */

LOCAL_INLINE uint8 E2E_Prv_P01CalcCRC8(const E2E_P01ConfigType * const Config_tp, uint8 Counter_u8, uint8 * Data_pu8)
{
	uint16          length_u16;
	uint8           byte_au8[2];
	uint8           crc_u8;
    uint8           e2eValue_u8 = (uint8)E2E_MASK_BYTE;
    uint8           crcValue_u8 = 0xFF;
	uint8           *ptr = Data_pu8;



    /* Data ID: low byte [0], high byte[1]  */
	byte_au8[0] = (uint8) (Config_tp->DataID);
	byte_au8[1] = (uint8) (Config_tp->DataID >> 8);

	/* Crc calculation over DataID */
	if(Config_tp->DataIDMode ==  E2E_P01_DATAID_BOTH)
	{
        /* if START-/XOR-values of CRC and E2E not equal an additional XOR of the start value must be done */
        crc_u8 = Crc_CalculateCRC8(&(byte_au8[0]), 1, ((uint8)E2E_MASK_BYTE), (e2eValue_u8 == crcValue_u8));
        crc_u8 = Crc_CalculateCRC8(&(byte_au8[1]), 1, crc_u8, FALSE);
	}
	else if(Config_tp->DataIDMode == E2E_P01_DATAID_LOW)
	{
        /* if START-/XOR-values of CRC and E2E not equal an additional XOR of the start value must be done */
        crc_u8 = Crc_CalculateCRC8(&(byte_au8[0]), 1, ((uint8)E2E_MASK_BYTE), (e2eValue_u8 == crcValue_u8));
	}
	else /* Config_tp->DataIDMode ==  E2E_P01_DATAID_ALT */
	{
		if (Counter_u8 % 2u)
		{
			/* counter is odd: low byte */
            /* if START-/XOR-values of CRC and E2E not equal an additional XOR of the start value must be done */
            crc_u8 = Crc_CalculateCRC8(&(byte_au8[0]), 1, ((uint8)E2E_MASK_BYTE), (e2eValue_u8 == crcValue_u8));
		}
		else
	{
			/* counter is even: high byte */
            /* if START-/XOR-values of CRC and E2E not equal an additional XOR of the start value must be done */
            crc_u8 = Crc_CalculateCRC8(&(byte_au8[1]), 1, ((uint8)E2E_MASK_BYTE), (e2eValue_u8 == crcValue_u8));
		}
	}

	/* Crc calculation over data stream (before byte with CRC), step 1 */
	length_u16 = Config_tp->CRCOffset / 8;

    crc_u8 = Crc_CalculateCRC8(ptr, length_u16, crc_u8, FALSE);

	/* Crc calculation over data stream (after byte with CRC), step 2 */
	length_u16 += 1;

	/* MISRA RULE 17.4 VIOLATION: Pointer arithmetic is NOT avoidable, index is not given in the interface */
	ptr    += length_u16;

	/* MISRA RULE 21.1 VIOLATION: (Config_tp->DataLength / 8) is at minimal length */
	length_u16  = (Config_tp->DataLength / 8) - length_u16;

    crc_u8 = Crc_CalculateCRC8(ptr, length_u16, crc_u8, FALSE);


	return(crc_u8);
}

/* E2E_PRV_P01_H */
#endif
