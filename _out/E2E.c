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

/*
**********************************************************************************************************************
Elementary Protocol Routines:
 -- E2E Wrapper for CRC8 SAE_J1850
 -- E2E Wrapper for CRC8-H2F
 -- Update Counter
 -- Auxiliary functions
**********************************************************************************************************************
*/

/*
**********************************************************************************************************************
 E2E Wrapper for CRC8 SAE_J1850
**********************************************************************************************************************
*/

/**
*******************************************************************************************************************
* E2E_CRC8u8
*
* \brief End to end communication wrapper for CRC8 routine
*
* Description: This function calculates a CRC over a uint8 variable using generator polynomial 0x2F.
*              0X1d provide function is redundant and is realised only as a call of Crc_CalculateCRC8
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8u8 call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint8  E2EData_u8         Data to protect, given in an uint8
* \param   uint8  E2E_StartValue_u8  StartValue for CRC calculation
* \return  uint8
Result of the CRC calculation
*
***********************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8u8(uint8  E2E_Data_u8, uint8 E2E_StartValue_u8)
{
	return(Crc_CalculateCRC8(&E2E_Data_u8, ((uint32)1), E2E_StartValue_u8 ^ ((uint8)CRC_XOR_VALUE8), FALSE));
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
***********************************************************************************************************************
* E2E_CRC8u8Array
*
* \brief End to end communication wrapper for CRC8 routine, used for an array of uint8
*
* Description: This function calculates a CRC over a uint8 array  using generator polynomial 0x2F.
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8u8Array call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint8  *E2EDataPtr_pu8       Data to protect, given in an array of uint8
* \param   uint32 E2E_ArrayLength_u32   Number of data elements in the array of size uint8
* \param   uint8  E2E_StartValue_u8     StartValue for CRC calculation
* \return  uint8                        Result of the CRC calculation
*
***********************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8u8Array(const uint8* E2E_DataPtr_pu8, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8)
{
	return(Crc_CalculateCRC8(E2E_DataPtr_pu8, E2E_ArrayLength_u32, E2E_StartValue_u8 ^ ((uint8)CRC_XOR_VALUE8), FALSE));
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
***********************************************************************************************************************
* E2E_CRC8u16
*
* \brief End to end communication wrapper for CRC8 routine
*
* Description: This function calculates a CRC over a uint16 variable using generator polynomial 0x2F.
*              The Calculation is done in the LSB first!
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as
*       		E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8u16 call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint16 E2EData_u16        Data to protect, given in an uint16
* \param   uint8  E2E_StartValue_u8  StartValue for CRC calculation
* \return  uint8                     Result of the CRC calculation
*
***********************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8u16(uint16 E2E_Data_u16, uint8 E2E_StartValue_u8)
{
	uint8       input_u8[2];


	/* least significant first */
	input_u8[0] = (uint8) E2E_Data_u16;
	input_u8[1] = (uint8) (E2E_Data_u16 >> 8);

	/* req.: E2E0107 and CRC042, 2x XORed with 0xFF, this is identical to no XOR operation (used here) */
	return(Crc_CalculateCRC8(&(input_u8[0]), ((uint32)2) , E2E_StartValue_u8 ^ ((uint8)CRC_XOR_VALUE8), FALSE));
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
***********************************************************************************************************************
* E2E_CRC8u16Array
*
* \brief End to end communication wrapper for CRC8 routine, used for an array of uint16
*
* Description: This function calculates a CRC over a uint16 array using generator polynomial 0x2F.
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8u16Array call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint16  *E2EDataPtr_pu16    Data to protect, given in an array of uint16
* \param   uint32 E2E_ArrayLength_u32  Number of data elements in the array of size uint16
* \param   uint8  E2E_StartValue_u8    StartValue for CRC calculation
* \return  uint8                       Result of the CRC calculation
*
***********************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8u16Array(const uint16* E2E_DataPtr_pu16, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8)
{
	uint8_least i_u8;
	uint8       crc_u8  = E2E_StartValue_u8;


	for (i_u8 = 0; i_u8 < E2E_ArrayLength_u32 ; i_u8++)
	{
	    /* Calculate CRC8 each word of the uint16 array*/
	    crc_u8 = E2E_CRC8u16((*E2E_DataPtr_pu16), E2E_StartValue_u8);

		E2E_StartValue_u8 = crc_u8 ^ ((uint8)E2E_MASK_BYTE);

		/* MISRA RULE 17.4 VIOLATION: Pointer increment is NOT avoidable, index is not given in the interface */
		E2E_DataPtr_pu16++;
	}


	return(crc_u8);
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
***********************************************************************************************************************
* E2E_CRC8u32
*
* \brief End to end communication wrapper for CRC8 routine
*
* Description: This function calculates a CRC over a uint32 variable using generator polynomial 0x2F.
*              The Calculation is done in the LSB first!
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8u32 call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint32 E2EData_u32         Data to protect, given in an uint32
* \param   uint8  E2E_StartValue_u8   StartValue for CRC calculation
* \return  uint8                      Result of the CRC calculation
*
***********************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8u32(uint32 E2E_Data_u32, uint8 E2E_StartValue_u8)
{
	uint8       input_u8[4];


	/* least significant first */
	input_u8[0] = (uint8) E2E_Data_u32;
	input_u8[1] = (uint8) (E2E_Data_u32 >> 8);
	input_u8[2] = (uint8) (E2E_Data_u32 >> 16);
	input_u8[3] = (uint8) (E2E_Data_u32 >> 24);

	/* req.: E2E0107 and CRC042, 2x XORed with 0xFF, this is identical to no XOR operation (used here) */
	return(Crc_CalculateCRC8(&(input_u8[0]), ((uint32)4) , E2E_StartValue_u8 ^ ((uint8)CRC_XOR_VALUE8), FALSE));
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
********************************************************************************************************************
* E2E_CRC8u32Array
*
* \brief End to end communication wrapper for CRC8 routine, used for an array of uint32
*
* Description: This function calculates a CRC over a uint32 array using generator polynomial 0x2F.
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8u32Array call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint32  *E2EDataPtr_pu32    Data to protect, given in an array of uint32
* \param   uint32 E2E_ArrayLength_u32  Number of data elements in the array of size uint32
* \param   uint8  E2E_StartValue_u8    StartValue for CRC calculation
* \return  uint8                       Result of the CRC calculation
*
*******************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8u32Array(const uint32* E2E_DataPtr_pu32, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8)
{
	uint8_least i_u8;
	uint8       crc_u8  = E2E_StartValue_u8;


	for (i_u8 = 0; i_u8 < E2E_ArrayLength_u32; i_u8++)
	{
		/* Calculate CRC8 each double word of the uint32 array*/
		crc_u8 = E2E_CRC8u32((*E2E_DataPtr_pu32), E2E_StartValue_u8);

		E2E_StartValue_u8 = crc_u8 ^ ((uint8)E2E_MASK_BYTE);

		/* MISRA RULE 17.4 VIOLATION: Pointer increment is NOT avoidable, index is not given in the interface */
		E2E_DataPtr_pu32++;
	}


	return(crc_u8);
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/*
**********************************************************************************************************************
 E2E Wrapper for CRC8-H2F
**********************************************************************************************************************
*/

/**
*******************************************************************************************************************
* E2E_CRC8H2Fu8
*
* \brief End to end communication wrapper for CRC8H2F routine
*
* Description: This function calculates a CRC over a uint8 variable using generator polynomial 0x2F.
*              0X1d provide function is redundant and is realised only as a call of Crc_CalculateCRC8H2F
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8H2Fu8 call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint8  E2EData_u8          Data to protect, given in an uint8
* \param   uint8  E2E_StartValue_u8   StartValue for CRC calculation
* \return  uint8                      Result of the CRC calculation
*
*******************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8H2Fu8(uint8 E2E_Data_u8, uint8 E2E_StartValue_u8)
{
	return(Crc_CalculateCRC8H2F(&E2E_Data_u8, ((uint32)1), E2E_StartValue_u8 ^ ((uint8)CRC_XOR_VALUE8), FALSE));
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
*******************************************************************************************************************
* E2E_CRC8H2Fu8Array
*
* \brief End to end communication wrapper for CRC8 routine, used for an array of uint8
*
* Description: This function calculates a CRC over a uint8 array  using generator polynomial 0x2F.
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8H2Fu8Array call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint8  *E2EDataPtr_pu8      Data to protect, given in an array of uint8
* \param   uint32 E2E_ArrayLength_u32  Number of data elements in the array of size uint8
* \param   uint8  E2E_StartValue_u8    StartValue for CRC calculation
* \return  uint8                       Result of the CRC calculation
*
*******************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8H2Fu8Array(const uint8* E2E_DataPtr_pu8, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8)
{
	return(Crc_CalculateCRC8H2F(E2E_DataPtr_pu8, E2E_ArrayLength_u32, E2E_StartValue_u8 ^ ((uint8)CRC_XOR_VALUE8), FALSE));
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
*******************************************************************************************************************
* E2E_CRC8H2Fu16
*
* \brief End to end communication wrapper for CRC8H2F routine
*
* Description: This function calculates a CRC over a uint16 variable using generator polynomial 0x2F.
*              The Calculation is done in the LSB first!
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8H2Fu16 call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint16 E2EData_u16         Data to protect, given in an uint16
* \param   uint8  E2E_StartValue_u8   StartValue for CRC calculation
* \return  uint8                      Result of the CRC calculation
*
*******************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8H2Fu16(uint16 E2E_Data_u16, uint8 E2E_StartValue_u8)
{
	uint8       input_u8[2];


	/* least significant first */
	input_u8[0] = (uint8) E2E_Data_u16;
	input_u8[1] = (uint8) (E2E_Data_u16 >> 8);

	/* req.: E2E0107 and CRC042, 2x XORed with 0xFF, this is identical to no XOR operation (used here) */
	return(Crc_CalculateCRC8H2F(&(input_u8[0]), ((uint32)2) , E2E_StartValue_u8 ^ ((uint8)CRC_XOR_VALUE8), FALSE));
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
*******************************************************************************************************************
* E2E_CRC8H2Fu16Array
*
* \brief End to end communication wrapper for CRC8 routine, used for an array of uint16
*
* Description: This function calculates a CRC over a uint16 array using generator polynomial 0x2F.
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8H2Fu16Array call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint16 *E2EDataPtr_pu16     Data to protect, given in an array of uint16
* \param   uint32 E2E_ArrayLength_u32  Number of data elements in the array of size uint16
* \param   uint8  E2E_StartValue_u8    StartValue for CRC calculation
* \return  uint8                       Result of the CRC calculation
*
*******************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8H2Fu16Array(const uint16* E2E_DataPtr_pu16, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8)
{
	uint8_least i_u8;
	uint8       crc_u8  = E2E_StartValue_u8;


	for (i_u8 = 0; i_u8 < E2E_ArrayLength_u32; i_u8++)
	{
		/* Calculate CRC8 each word of the uint16 array*/
		crc_u8 = E2E_CRC8H2Fu16((*E2E_DataPtr_pu16), E2E_StartValue_u8);

		E2E_StartValue_u8 = crc_u8 ^ ((uint8)E2E_MASK_BYTE);

		/* MISRA RULE 17.4 VIOLATION: Pointer increment is NOT avoidable, index is not given in the interface */
		E2E_DataPtr_pu16++;
	}


	return(crc_u8);
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
*******************************************************************************************************************
* E2E_CRC8H2Fu32
*
* \brief End to end communication wrapper for CRC8 routine
*
* Description: This function calculates a CRC over a uint32 variable using generator polynomial 0x2F.
*              The Calculation is done in the LSB first!
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8H2Fu32 call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint32 E2EData_u32         Data to protect, given in an uint32
* \param   uint8  E2E_StartValue_u8   StartValue for CRC calculation
* \return  uint8                      Result of the CRC calculation
*
*******************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8H2Fu32(uint32 E2E_Data_u32, uint8 E2E_StartValue_u8)
{
	uint8       input_u8[4];


	/* least significant first */
	input_u8[0] = (uint8) E2E_Data_u32;
	input_u8[1] = (uint8) (E2E_Data_u32 >> 8);
	input_u8[2] = (uint8) (E2E_Data_u32 >> 16);
	input_u8[3] = (uint8) (E2E_Data_u32 >> 24);

	/* req.: E2E0107 and CRC042, 2x XORed with 0xFF, this is identical to no XOR operation (used here) */
	return(Crc_CalculateCRC8H2F(&(input_u8[0]), ((uint32)4) , E2E_StartValue_u8 ^ ((uint8)CRC_XOR_VALUE8), FALSE));
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/**
*******************************************************************************************************************
* E2E_CRC8H2Fu32Array
*
* \brief End to end communication wrapper for CRC8 routine, used for an array of uint32
*
* Description: This function calculates a CRC over a uint32 array using generator polynomial 0x2F.
*
* Restrictions: When calculating a resulting CRC by multiple calls, the first call shall use 0xFF as E2E_Startvalue.
*               For the subsequent calls, the caller shall generate E2E_Startvalue as following:
*               The result of the previous E2E_CRC8H2Fu32Array call has to be XORed with 0xFF
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint32  *E2EDataPtr_pu32    Data to protect, given in an array of uint32
* \param   uint32 E2E_ArrayLength_u32  Number of data elements in the array of size uint32
* \param   uint8  E2E_StartValue_u8    StartValue for CRC calculation
* \return  uint8                       Result of the CRC calculation
*
*******************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_CRC8H2Fu32Array(const uint32* E2E_DataPtr_pu32, uint32 E2E_ArrayLength_u32, uint8 E2E_StartValue_u8)
{
	uint8_least i_u8;
	uint8       crc_u8  = E2E_StartValue_u8;


	for (i_u8 = 0; i_u8 < E2E_ArrayLength_u32; i_u8++)
	{
		/* Calculate CRC8 each double word of the uint32 array*/
		crc_u8 = E2E_CRC8H2Fu32((*E2E_DataPtr_pu32), E2E_StartValue_u8);

		E2E_StartValue_u8 = crc_u8 ^ ((uint8)E2E_MASK_BYTE);

		/* MISRA RULE 17.4 VIOLATION: Pointer increment is NOT avoidable, index is not given in the interface */
		E2E_DataPtr_pu32++;
	}


	return(crc_u8);
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/*
 **********************************************************************************************************************
 Update Counter
 **********************************************************************************************************************
*/
/**
*******************************************************************************************************************
* E2E_UpdateCounter
*
* \brief Increases a counter by one and resets the counter to zero in the limit of 14 is reached
*
* Description: Primitive function for E2E library.
*              Service increases a counter until the limit '14' is reached.
*              Service resets the counter in case a of the limit is reached.
*              This corresponds to a functionality: counter = (counter++) %14
*              Service routine is realised by inlining a more generalised private function of the E2E library
*
*              This service routine should not to be used in the implementation of the E2E library with respect to the
*              resource consumption by a call by value of the counter and the consecutive required update of
*              the original counter. Instead use the routine: prv_E2E_IncreaseCounter
*
* Dependencies:
*   -
*
* Resources:
*   -
*
* \param   uint8  Counter_u8    Counts either the send requests (P01 and P03) or the transmission requests (P02)
* \return  void
*
*******************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

uint8 E2E_UpdateCounter(uint8  Counter_u8)
{
	return((Counter_u8 + 1u) % E2E_MODCOUNTER);
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"

/*
 **********************************************************************************************************************
 Auxiliary functions
 **********************************************************************************************************************
*/
/**
*******************************************************************************************************************
* E2E_GetVersionInfo
*
* \brief private routine to spend information about the version of the library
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
* \param   Std_VersionInfoType *VersionInfo  Pointer to the version structure
* \return  void
*
*******************************************************************************************************************
*/
#define E2E_START_SEC_CODE
#include "E2E_MemMap.h"

void E2E_GetVersionInfo(Std_VersionInfoType * VersionInfo_tp)
{
	VersionInfo_tp->vendorID = E2E_VENDOR_ID;
	VersionInfo_tp->moduleID = E2E_MODULE_ID;
	VersionInfo_tp->sw_major_version = E2E_SW_MAJOR_VERSION;
	VersionInfo_tp->sw_minor_version = E2E_SW_MINOR_VERSION;
	VersionInfo_tp->sw_patch_version=  E2E_SW_PATCH_VERSION;
}

#define E2E_STOP_SEC_CODE
#include "E2E_MemMap.h"
