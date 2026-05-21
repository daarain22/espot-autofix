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


#ifndef CRC_PRV_SRV_HW_H
#define CRC_PRV_SRV_HW_H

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
LOCAL_INLINE void Crc_Prv_ReverseBytes_Hw(uint32* Crc_data_u32);
LOCAL_INLINE uint32 Crc_Prv_Convert_AU8ToU32_Hw(const uint8 * Crc_data_au8, uint8_least arrayLength_u8);
/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
*/
/**
**********************************************************************************************************************
* Crc_Prv_ReverseBytes_Hw
*
* \brief reverses 4 bytes
*
* \param    uint32*      Crc_data_u32,           input data for the crc calculation
**********************************************************************************************************************
*/
LOCAL_INLINE void Crc_Prv_ReverseBytes_Hw(uint32* Crc_data_u32)
{
    uint32 output_u32;


    /* output_u32 gets *Crc_data_u32 with reversed bytes */

    /* First, the byte on position one is shifted to position 4 */
    output_u32  = ((* Crc_data_u32) >> 24);

    /* Second, the position two is shifted to position three */
    output_u32 ^= (((* Crc_data_u32) & 0x00FF0000) >> 8);

    /* Third, the position three is shifted to position two */
    output_u32 ^= (((* Crc_data_u32) & 0x0000FF00) << 8);

    /* Fourth, the position four is shifted to position one */
    output_u32 ^= (((* Crc_data_u32) & 0x000000FF) << 24);

    /* Finally, *Crc_data_u32 gets the data of output_u32. This step completes the byte reversal. */
    *Crc_data_u32 = output_u32;
}

/**
**********************************************************************************************************************
* Crc_Prv_CastAU8ToU32
*
* \brief Casting an 8 byte array with four elements to uint32. This is done independently of the byte endianness.
*
* \param    uint8*      Crc_data_au8,           input for the casting.
* \param    uint8_least arrayLength_u8          the amount of 8-byte fields in the array, to be casted
**********************************************************************************************************************
*/
LOCAL_INLINE uint32 Crc_Prv_Convert_AU8ToU32_Hw(const uint8 * Crc_data_au8, uint8_least arrayLength_u8)
{
    uint32 output_u32;
    const uint8* data_u8_ptr = Crc_data_au8;
    uint8_least i_u8; /* Used for counting in loops */


    output_u32 =  ((uint32)(*data_u8_ptr));

    /* In a loop it goes through the 8 byte array and concatenates the array-elements to a single uint32 */
    for(i_u8 = 1; i_u8 < arrayLength_u8; i_u8++)
    {
        /* Shifting 8 bits = 1 byte */
        output_u32  <<= 8;
        data_u8_ptr ++;
        output_u32  ^= ((uint32)(*data_u8_ptr));
    }

    return (output_u32);
}

/* CRC_PRV_SRV_HW_H */
#endif
