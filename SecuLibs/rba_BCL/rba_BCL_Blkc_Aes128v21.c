/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_BCL$
 * $Class_____:C$
 * $Name______:rba_BCL_Blkc_Aes128v21$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/






























































































































/*****************************************************************
 * $Id: 346214e17ce8344b9f0bf95955388db94956f372 $
 * DO NOT MODIFY! This file is auto-generated!
 */
/*!
 * \file
 * \brief AES block cipher with 128 bit key length,
 *		  variant 21.
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *	   <robert.szerwinski@de.bosch.com>
 *
 * Advanced Encryption Standard (AES) Block Cipher
 * w/ 128 bit key length, using normal key scheduling.
 *
 * Variant optimised for code segment usage, based on 32 bit
 * unsigned integers. All uint32 words will be stored in
 * little endian byte order, input and output parameters are
 * arrays of bytes and (by convention) in little endian byte order.
 */
#include "rba_BCL_Blkc_Aes128v21.h"
#include "rba_BCL_Core_common.h"
#include "rba_BCL_Core_au32lib.h"






















/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief The AES polynomial
 *
 * The AES polynomial, i.e. m(x).
 */
#define rba_BCL_Blkc_Aes128v21_POLY_u32			((uint32)0x11bU)

/*!
 * \brief Lowest byte of the AES polynomial
 *
 * Lowest byte of the AES polynomial, i.e. m(x)+x^8,
 * used in the implementation of the mix columns
 * transformation, rba_BCL_Blkc_Aes128v21_MixColumns.
 */
#define rba_BCL_Blkc_Aes128v21_POLYL_u32		((uint32)0x1bU)


/*!
 * \brief Shifted version of the AES polynomial
 *
 * The AES polynomial divided by x, i.e. (m(x)+1) * x^{-1},
 * used in the implementation of the inverse mix columns
 * transformation, rba_BCL_Blkc_Aes128v21_InvMixColumns().
 */
#define rba_BCL_Blkc_Aes128v21_POLYLS_u32	((uint32)0x8dU)


/*! First AES round constant, i.e., x. */
#define rba_BCL_Blkc_Aes128v21_FIRST_ROUNDCONST_u32	((uint32)0x01U)

/*! Last AES round constant for 10 rounds, i.e., x^9. */
#define rba_BCL_Blkc_Aes128v21_LAST_ROUNDCONST_u32	((uint32)0x36U)

/*! Number of rounds for AES-128 */
#define rba_BCL_Blkc_Aes128v21_NUM_ROUNDS	10U


/************************************************************
 * Private declarations
 */














#define rba_BCL_Blkc_START_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief Aes128v21 forward S-Box.
 *
 * Forward S-Box for Aes128v21.
 */
static
const uint8 rba_BCL_Blkc_Aes128v21_sbox_au8[256];


#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)

/*!
 * \brief Inverse Aes128v21 S-Box
 *
 * Inverse AES S-Box.
 */
static
const uint8 rba_BCL_Blkc_Aes128v21_invSbox_au8[256];

#endif /* (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1) */

#define rba_BCL_Blkc_STOP_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"





/*!
 * \brief Multiply the given polynomial by x mod m(x).
 *	\param[in] val_u32	Polynomial to multiply by x (lower byte).
 *	\return				\a val_u32 multiplied by x.
 *
 * Inline function that multiplies the given polynomial in
 * the least significant byte of \a val_u32 by x and reduces
 * modulo the AES polynomial m(x).
 * The result will also be stored in the least significant byte.
 */
LOCAL_INLINE
uint32 rba_BCL_Blkc_Aes128v21_Xtimes(
		const uint32 val_u32 );


/*!
 * \brief Multiply four given polynomials by x mod m(x).
 *	\param[in]	vals_u32	Polynomials to multiply by x.
 *	\return		Each polynomial in \a vals_u32 multiplied by x.
 *
 * Inline function that multiplies the given polynomials in
 * \a vals_u32 by x and reduces modulo the AES polynomial m(x).
 * Each byte in \a vals_u32 and the return value is considered
 * an independent polynomial.
 */
LOCAL_INLINE
uint32 rba_BCL_Blkc_Aes128v21_Xtimes4(
		const uint32 vals_u32 );

		

/*!
 * \brief Apply AddRoundKey transformation.
 *	\param[in,out] state_pau32		State to transform.
 *	\param[in]	   roundKey_pau32	Current round key.
 *
 * Apply AddRoundKey transformation to given state at
 * \a state_pau32, using the current round key at
 * \a roundKey_pau32.
 */
LOCAL_INLINE
void rba_BCL_Blkc_Aes128v21_AddRoundKey(
		uint32 state_pau32[4],
		const uint32 roundKey_pau32[4] );
	
#define rba_BCL_Blkc_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"	
		
/*!
 * \brief Rotate one byte to the right and apply S-Box.
 *	\param[in]	col_u32	Input column.
 *	\return		Result column.
 *
 * Rotate the given column in \a col_u32 right by one byte
 * and apply AES S-Box to all bytes.
 */
static
uint32 rba_BCL_Blkc_Aes128v21_RotSubBytes(
		const uint32 col_u32 );


/*!
 * \brief Apply MixColumn transformation to one column.
 *	\param[in,out] col_pu32
 *							 In: current column.
 *							 Out: column after MixColumn transformation.
 *
 * Apply MixColumn transformation to the given column at \a col_pu32
 * and store transformed column back at \a col_pu32.
 */
static
void rba_BCL_Blkc_Aes128v21_MixColumn(
		uint32 *col_pu32 );

/*!
 * \brief Apply SubBytes and ShitRows transformation to one column.
 *	\param[in] col0_pu32	First column.
 *	\param[in] col1_pu32	Second column.
 *	\param[in] col2_pu32	Third column.
 *	\param[in] col3_pu32	Fourth column.
 *	\param[in] sbox_pau8	Pointer to S-Box to be used.
 *	\return					Resulting column.
 *
 * Apply the SubBytes transformation using the S-Box specified
 * by \a sbox_pau8, using the diagonal bytes of the given
 * input columns. Return the result for this column.
 */
static
uint32 rba_BCL_Blkc_Aes128v21_SubShifted(
		const uint32 *col0_pu32,
		const uint32 *col1_pu32,
		const uint32 *col2_pu32,
		const uint32 *col3_pu32,
		const uint8 sbox_pau8[256] );

/*!
 * \brief Apply combined SubBytes and ShiftRows transformations.
 *	\param[in,out] state_pau32	State to transform.
 *
 * Apply SubBytes and ShiftRows transformations to given
 * state and write result to same location.
 */
static
void rba_BCL_Blkc_Aes128v21_SubBytesShiftRows(
		uint32 state_pau32[4] );

/*!
 * \brief Apply MixColumns transformation.
 *	\param[in,out] state_pau32	State to transform.
 *
 * Apply MixColumns transformation to all columns in the given state.
 * Write result at same location.
 */
static
void rba_BCL_Blkc_Aes128v21_MixColumns(
		uint32 state_pau32[4] );



#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)


/*!
 * \brief Apply combined InvShiftRows and InvSubBytes transformation.
 *	\param[in,out] state_pau32	State to transform.
 *
 * Apply the inverse SubBytes and inverse ShiftRows transformations
 * to state and store result at same location.
 */
static
void rba_BCL_Blkc_Aes128v21_InvShiftRowsSubBytes(
		uint32 state_pau32[4] );

/*!
 * \brief Apply InvMixColumn transformation to one column.
 *	\param[in,out] col_pu32	Pointer to column to transform,
 *							will also hold result.
 *
 * Apply inverse MixCoulmn transformation to the column given
 * at \a col_pu32 and store result at same location.
 */
static
void rba_BCL_Blkc_Aes128v21_InvMixColumn(
		uint32 *col_pu32 );


/*!
 * \brief Apply inverse MixColumns transformation.
 *	\param[in,out] state_pau32	State to transform.
 *
 * Apply inverse MixColumns transformation to given state and
 * store result at same location.
 */
static
void rba_BCL_Blkc_Aes128v21_InvMixColumns(
		uint32 state_pau32[4] );


#endif /* (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1) */

#define rba_BCL_Blkc_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"


































/************************************************************
 * Private implementation
 */














#define rba_BCL_Blkc_START_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"

static
const uint8 rba_BCL_Blkc_Aes128v21_sbox_au8[256] =
{
	(uint8)0x63, (uint8)0x7c, (uint8)0x77, (uint8)0x7b, (uint8)0xf2, (uint8)0x6b, (uint8)0x6f, (uint8)0xc5,
	(uint8)0x30, (uint8)0x01, (uint8)0x67, (uint8)0x2b, (uint8)0xfe, (uint8)0xd7, (uint8)0xab, (uint8)0x76,
	(uint8)0xca, (uint8)0x82, (uint8)0xc9, (uint8)0x7d, (uint8)0xfa, (uint8)0x59, (uint8)0x47, (uint8)0xf0,
	(uint8)0xad, (uint8)0xd4, (uint8)0xa2, (uint8)0xaf, (uint8)0x9c, (uint8)0xa4, (uint8)0x72, (uint8)0xc0,
	(uint8)0xb7, (uint8)0xfd, (uint8)0x93, (uint8)0x26, (uint8)0x36, (uint8)0x3f, (uint8)0xf7, (uint8)0xcc,
	(uint8)0x34, (uint8)0xa5, (uint8)0xe5, (uint8)0xf1, (uint8)0x71, (uint8)0xd8, (uint8)0x31, (uint8)0x15,
	(uint8)0x04, (uint8)0xc7, (uint8)0x23, (uint8)0xc3, (uint8)0x18, (uint8)0x96, (uint8)0x05, (uint8)0x9a,
	(uint8)0x07, (uint8)0x12, (uint8)0x80, (uint8)0xe2, (uint8)0xeb, (uint8)0x27, (uint8)0xb2, (uint8)0x75,
	(uint8)0x09, (uint8)0x83, (uint8)0x2c, (uint8)0x1a, (uint8)0x1b, (uint8)0x6e, (uint8)0x5a, (uint8)0xa0,
	(uint8)0x52, (uint8)0x3b, (uint8)0xd6, (uint8)0xb3, (uint8)0x29, (uint8)0xe3, (uint8)0x2f, (uint8)0x84,
	(uint8)0x53, (uint8)0xd1, (uint8)0x00, (uint8)0xed, (uint8)0x20, (uint8)0xfc, (uint8)0xb1, (uint8)0x5b,
	(uint8)0x6a, (uint8)0xcb, (uint8)0xbe, (uint8)0x39, (uint8)0x4a, (uint8)0x4c, (uint8)0x58, (uint8)0xcf,
	(uint8)0xd0, (uint8)0xef, (uint8)0xaa, (uint8)0xfb, (uint8)0x43, (uint8)0x4d, (uint8)0x33, (uint8)0x85,
	(uint8)0x45, (uint8)0xf9, (uint8)0x02, (uint8)0x7f, (uint8)0x50, (uint8)0x3c, (uint8)0x9f, (uint8)0xa8,
	(uint8)0x51, (uint8)0xa3, (uint8)0x40, (uint8)0x8f, (uint8)0x92, (uint8)0x9d, (uint8)0x38, (uint8)0xf5,
	(uint8)0xbc, (uint8)0xb6, (uint8)0xda, (uint8)0x21, (uint8)0x10, (uint8)0xff, (uint8)0xf3, (uint8)0xd2,
	(uint8)0xcd, (uint8)0x0c, (uint8)0x13, (uint8)0xec, (uint8)0x5f, (uint8)0x97, (uint8)0x44, (uint8)0x17,
	(uint8)0xc4, (uint8)0xa7, (uint8)0x7e, (uint8)0x3d, (uint8)0x64, (uint8)0x5d, (uint8)0x19, (uint8)0x73,
	(uint8)0x60, (uint8)0x81, (uint8)0x4f, (uint8)0xdc, (uint8)0x22, (uint8)0x2a, (uint8)0x90, (uint8)0x88,
	(uint8)0x46, (uint8)0xee, (uint8)0xb8, (uint8)0x14, (uint8)0xde, (uint8)0x5e, (uint8)0x0b, (uint8)0xdb,
	(uint8)0xe0, (uint8)0x32, (uint8)0x3a, (uint8)0x0a, (uint8)0x49, (uint8)0x06, (uint8)0x24, (uint8)0x5c,
	(uint8)0xc2, (uint8)0xd3, (uint8)0xac, (uint8)0x62, (uint8)0x91, (uint8)0x95, (uint8)0xe4, (uint8)0x79,
	(uint8)0xe7, (uint8)0xc8, (uint8)0x37, (uint8)0x6d, (uint8)0x8d, (uint8)0xd5, (uint8)0x4e, (uint8)0xa9,
	(uint8)0x6c, (uint8)0x56, (uint8)0xf4, (uint8)0xea, (uint8)0x65, (uint8)0x7a, (uint8)0xae, (uint8)0x08,
	(uint8)0xba, (uint8)0x78, (uint8)0x25, (uint8)0x2e, (uint8)0x1c, (uint8)0xa6, (uint8)0xb4, (uint8)0xc6,
	(uint8)0xe8, (uint8)0xdd, (uint8)0x74, (uint8)0x1f, (uint8)0x4b, (uint8)0xbd, (uint8)0x8b, (uint8)0x8a,
	(uint8)0x70, (uint8)0x3e, (uint8)0xb5, (uint8)0x66, (uint8)0x48, (uint8)0x03, (uint8)0xf6, (uint8)0x0e,
	(uint8)0x61, (uint8)0x35, (uint8)0x57, (uint8)0xb9, (uint8)0x86, (uint8)0xc1, (uint8)0x1d, (uint8)0x9e,
	(uint8)0xe1, (uint8)0xf8, (uint8)0x98, (uint8)0x11, (uint8)0x69, (uint8)0xd9, (uint8)0x8e, (uint8)0x94,
	(uint8)0x9b, (uint8)0x1e, (uint8)0x87, (uint8)0xe9, (uint8)0xce, (uint8)0x55, (uint8)0x28, (uint8)0xdf,
	(uint8)0x8c, (uint8)0xa1, (uint8)0x89, (uint8)0x0d, (uint8)0xbf, (uint8)0xe6, (uint8)0x42, (uint8)0x68,
	(uint8)0x41, (uint8)0x99, (uint8)0x2d, (uint8)0x0f, (uint8)0xb0, (uint8)0x54, (uint8)0xbb, (uint8)0x16
};



#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)

static
const uint8 rba_BCL_Blkc_Aes128v21_invSbox_au8[256] =
{
	(uint8)0x52, (uint8)0x09, (uint8)0x6a, (uint8)0xd5, (uint8)0x30, (uint8)0x36, (uint8)0xa5, (uint8)0x38,
	(uint8)0xbf, (uint8)0x40, (uint8)0xa3, (uint8)0x9e, (uint8)0x81, (uint8)0xf3, (uint8)0xd7, (uint8)0xfb,
	(uint8)0x7c, (uint8)0xe3, (uint8)0x39, (uint8)0x82, (uint8)0x9b, (uint8)0x2f, (uint8)0xff, (uint8)0x87,
	(uint8)0x34, (uint8)0x8e, (uint8)0x43, (uint8)0x44, (uint8)0xc4, (uint8)0xde, (uint8)0xe9, (uint8)0xcb,
	(uint8)0x54, (uint8)0x7b, (uint8)0x94, (uint8)0x32, (uint8)0xa6, (uint8)0xc2, (uint8)0x23, (uint8)0x3d,
	(uint8)0xee, (uint8)0x4c, (uint8)0x95, (uint8)0x0b, (uint8)0x42, (uint8)0xfa, (uint8)0xc3, (uint8)0x4e,
	(uint8)0x08, (uint8)0x2e, (uint8)0xa1, (uint8)0x66, (uint8)0x28, (uint8)0xd9, (uint8)0x24, (uint8)0xb2,
	(uint8)0x76, (uint8)0x5b, (uint8)0xa2, (uint8)0x49, (uint8)0x6d, (uint8)0x8b, (uint8)0xd1, (uint8)0x25,
	(uint8)0x72, (uint8)0xf8, (uint8)0xf6, (uint8)0x64, (uint8)0x86, (uint8)0x68, (uint8)0x98, (uint8)0x16,
	(uint8)0xd4, (uint8)0xa4, (uint8)0x5c, (uint8)0xcc, (uint8)0x5d, (uint8)0x65, (uint8)0xb6, (uint8)0x92,
	(uint8)0x6c, (uint8)0x70, (uint8)0x48, (uint8)0x50, (uint8)0xfd, (uint8)0xed, (uint8)0xb9, (uint8)0xda,
	(uint8)0x5e, (uint8)0x15, (uint8)0x46, (uint8)0x57, (uint8)0xa7, (uint8)0x8d, (uint8)0x9d, (uint8)0x84,
	(uint8)0x90, (uint8)0xd8, (uint8)0xab, (uint8)0x00, (uint8)0x8c, (uint8)0xbc, (uint8)0xd3, (uint8)0x0a,
	(uint8)0xf7, (uint8)0xe4, (uint8)0x58, (uint8)0x05, (uint8)0xb8, (uint8)0xb3, (uint8)0x45, (uint8)0x06,
	(uint8)0xd0, (uint8)0x2c, (uint8)0x1e, (uint8)0x8f, (uint8)0xca, (uint8)0x3f, (uint8)0x0f, (uint8)0x02,
	(uint8)0xc1, (uint8)0xaf, (uint8)0xbd, (uint8)0x03, (uint8)0x01, (uint8)0x13, (uint8)0x8a, (uint8)0x6b,
	(uint8)0x3a, (uint8)0x91, (uint8)0x11, (uint8)0x41, (uint8)0x4f, (uint8)0x67, (uint8)0xdc, (uint8)0xea,
	(uint8)0x97, (uint8)0xf2, (uint8)0xcf, (uint8)0xce, (uint8)0xf0, (uint8)0xb4, (uint8)0xe6, (uint8)0x73,
	(uint8)0x96, (uint8)0xac, (uint8)0x74, (uint8)0x22, (uint8)0xe7, (uint8)0xad, (uint8)0x35, (uint8)0x85,
	(uint8)0xe2, (uint8)0xf9, (uint8)0x37, (uint8)0xe8, (uint8)0x1c, (uint8)0x75, (uint8)0xdf, (uint8)0x6e,
	(uint8)0x47, (uint8)0xf1, (uint8)0x1a, (uint8)0x71, (uint8)0x1d, (uint8)0x29, (uint8)0xc5, (uint8)0x89,
	(uint8)0x6f, (uint8)0xb7, (uint8)0x62, (uint8)0x0e, (uint8)0xaa, (uint8)0x18, (uint8)0xbe, (uint8)0x1b,
	(uint8)0xfc, (uint8)0x56, (uint8)0x3e, (uint8)0x4b, (uint8)0xc6, (uint8)0xd2, (uint8)0x79, (uint8)0x20,
	(uint8)0x9a, (uint8)0xdb, (uint8)0xc0, (uint8)0xfe, (uint8)0x78, (uint8)0xcd, (uint8)0x5a, (uint8)0xf4,
	(uint8)0x1f, (uint8)0xdd, (uint8)0xa8, (uint8)0x33, (uint8)0x88, (uint8)0x07, (uint8)0xc7, (uint8)0x31,
	(uint8)0xb1, (uint8)0x12, (uint8)0x10, (uint8)0x59, (uint8)0x27, (uint8)0x80, (uint8)0xec, (uint8)0x5f,
	(uint8)0x60, (uint8)0x51, (uint8)0x7f, (uint8)0xa9, (uint8)0x19, (uint8)0xb5, (uint8)0x4a, (uint8)0x0d,
	(uint8)0x2d, (uint8)0xe5, (uint8)0x7a, (uint8)0x9f, (uint8)0x93, (uint8)0xc9, (uint8)0x9c, (uint8)0xef,
	(uint8)0xa0, (uint8)0xe0, (uint8)0x3b, (uint8)0x4d, (uint8)0xae, (uint8)0x2a, (uint8)0xf5, (uint8)0xb0,
	(uint8)0xc8, (uint8)0xeb, (uint8)0xbb, (uint8)0x3c, (uint8)0x83, (uint8)0x53, (uint8)0x99, (uint8)0x61,
	(uint8)0x17, (uint8)0x2b, (uint8)0x04, (uint8)0x7e, (uint8)0xba, (uint8)0x77, (uint8)0xd6, (uint8)0x26,
	(uint8)0xe1, (uint8)0x69, (uint8)0x14, (uint8)0x63, (uint8)0x55, (uint8)0x21, (uint8)0x0c, (uint8)0x7d
};

#endif /* (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1) */

#define rba_BCL_Blkc_STOP_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"



LOCAL_INLINE
uint32 rba_BCL_Blkc_Aes128v21_Xtimes(
		const uint32 val_u32 )
{
	return
	(
		  (uint32)(val_u32 << 1)
		^ ((uint32)(val_u32 >> 7) * rba_BCL_Blkc_Aes128v21_POLY_u32)
	);
}

LOCAL_INLINE
uint32 rba_BCL_Blkc_Aes128v21_Xtimes4(
		const uint32 vals_u32 )
{
	uint32 high_u32;
	
	high_u32 = vals_u32 & (uint32)0x80808080U;
	return
	(
		  ((uint32)((vals_u32 ^ high_u32) << 1))
		^ ((uint32)(high_u32 >> 7) * rba_BCL_Blkc_Aes128v21_POLYL_u32)
	);
}

LOCAL_INLINE
void rba_BCL_Blkc_Aes128v21_AddRoundKey(
		uint32 state_pau32[4],
		const uint32 roundKey_pau32[4] )
{
	state_pau32[0] ^= roundKey_pau32[0];
	state_pau32[1] ^= roundKey_pau32[1];
	state_pau32[2] ^= roundKey_pau32[2];
	state_pau32[3] ^= roundKey_pau32[3];
}

#define rba_BCL_Blkc_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

static
uint32 rba_BCL_Blkc_Aes128v21_RotSubBytes(
		const uint32 col_u32 )
{
	uint32 tmp_u32;
	
	tmp_u32 = (uint32)rba_BCL_Blkc_Aes128v21_sbox_au8[
						  rba_BCL_Core_BitOps_ExtrByte( col_u32, 1U)];
	tmp_u32 = rba_BCL_Core_BitOps_InsByte( tmp_u32,
					(uint32)rba_BCL_Blkc_Aes128v21_sbox_au8[
						  rba_BCL_Core_BitOps_ExtrByte( col_u32, 2U)],
					1U );
	tmp_u32 = rba_BCL_Core_BitOps_InsByte( tmp_u32,
					(uint32)rba_BCL_Blkc_Aes128v21_sbox_au8[
						  rba_BCL_Core_BitOps_ExtrByte( col_u32, 3U)],
					2U );
	tmp_u32 = rba_BCL_Core_BitOps_InsByte( tmp_u32,
					(uint32)rba_BCL_Blkc_Aes128v21_sbox_au8[
						  rba_BCL_Core_BitOps_ExtrByte( col_u32, 0U)],
					3U );
	
	return tmp_u32;
}


static
void rba_BCL_Blkc_Aes128v21_MixColumn(
		uint32 *col_pu32 )
{
	uint32 rot3_u32;

	rot3_u32 = rba_BCL_Core_BitOps_Rol8( *col_pu32, 3U );
	*col_pu32 = rot3_u32
		^ rba_BCL_Core_BitOps_Rol8( *col_pu32, 2U )
		^ rba_BCL_Core_BitOps_Rol8( *col_pu32, 1U )
		^ rba_BCL_Blkc_Aes128v21_Xtimes4( *col_pu32 ^ rot3_u32 );
}


static
uint32 rba_BCL_Blkc_Aes128v21_SubShifted(
		const uint32 *col0_pu32,
		const uint32 *col1_pu32,
		const uint32 *col2_pu32,
		const uint32 *col3_pu32,
		const uint8 sbox_pau8[256] )
{
	uint32 col0_u32;

	col0_u32 = (uint32)sbox_pau8[ rba_BCL_Core_BitOps_ExtrByte(*col0_pu32, 0U) ];
	col0_u32 = rba_BCL_Core_BitOps_InsByte( col0_u32,
				(uint32)sbox_pau8[ rba_BCL_Core_BitOps_ExtrByte(*col1_pu32, 1U) ], 1U );
	col0_u32 = rba_BCL_Core_BitOps_InsByte( col0_u32,
				(uint32)sbox_pau8[ rba_BCL_Core_BitOps_ExtrByte(*col2_pu32, 2U) ], 2U );
	col0_u32 = rba_BCL_Core_BitOps_InsByte( col0_u32,
				(uint32)sbox_pau8[ rba_BCL_Core_BitOps_ExtrByte(*col3_pu32, 3U) ], 3U );

	return col0_u32;
}

static
void rba_BCL_Blkc_Aes128v21_SubBytesShiftRows(
		uint32 state_pau32[4] )
{
	uint32 col0_u32, col1_u32, col2_u32, col3_u32;


	col0_u32 = rba_BCL_Blkc_Aes128v21_SubShifted(
			&state_pau32[0], &state_pau32[1], &state_pau32[2], &state_pau32[3],
			rba_BCL_Blkc_Aes128v21_sbox_au8 );
	col1_u32 = rba_BCL_Blkc_Aes128v21_SubShifted(
			&state_pau32[1], &state_pau32[2], &state_pau32[3], &state_pau32[0],
			rba_BCL_Blkc_Aes128v21_sbox_au8 );
	col2_u32 = rba_BCL_Blkc_Aes128v21_SubShifted(
			&state_pau32[2], &state_pau32[3], &state_pau32[0], &state_pau32[1],
			rba_BCL_Blkc_Aes128v21_sbox_au8 );
	col3_u32 = rba_BCL_Blkc_Aes128v21_SubShifted(
			&state_pau32[3], &state_pau32[0], &state_pau32[1], &state_pau32[2],
			rba_BCL_Blkc_Aes128v21_sbox_au8 );


	state_pau32[0] = col0_u32;
	state_pau32[1] = col1_u32;
	state_pau32[2] = col2_u32;
	state_pau32[3] = col3_u32;
}


static
void rba_BCL_Blkc_Aes128v21_MixColumns(
		uint32 state_pau32[4] )
{
	rba_BCL_Blkc_Aes128v21_MixColumn( &state_pau32[0] );
	rba_BCL_Blkc_Aes128v21_MixColumn( &state_pau32[1] );
	rba_BCL_Blkc_Aes128v21_MixColumn( &state_pau32[2] );
	rba_BCL_Blkc_Aes128v21_MixColumn( &state_pau32[3] );
}



#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)


static
void rba_BCL_Blkc_Aes128v21_InvShiftRowsSubBytes(
		uint32 state_pau32[4] )
{
	uint32 col0_u32, col1_u32, col2_u32, col3_u32;


	col0_u32 = rba_BCL_Blkc_Aes128v21_SubShifted(
			&state_pau32[0], &state_pau32[3], &state_pau32[2], &state_pau32[1],
			rba_BCL_Blkc_Aes128v21_invSbox_au8 );
	col1_u32 = rba_BCL_Blkc_Aes128v21_SubShifted(
			&state_pau32[1], &state_pau32[0], &state_pau32[3], &state_pau32[2],
			rba_BCL_Blkc_Aes128v21_invSbox_au8 );
	col2_u32 = rba_BCL_Blkc_Aes128v21_SubShifted(
			&state_pau32[2], &state_pau32[1], &state_pau32[0], &state_pau32[3],
			rba_BCL_Blkc_Aes128v21_invSbox_au8 );
	col3_u32 = rba_BCL_Blkc_Aes128v21_SubShifted(
			&state_pau32[3], &state_pau32[2], &state_pau32[1], &state_pau32[0],
			rba_BCL_Blkc_Aes128v21_invSbox_au8 );


	state_pau32[0] = col0_u32;
	state_pau32[1] = col1_u32;
	state_pau32[2] = col2_u32;
	state_pau32[3] = col3_u32;
}


static
void rba_BCL_Blkc_Aes128v21_InvMixColumn(
	uint32 *col_pu32 )
{
	uint32 tmp_u32;

	tmp_u32 = rba_BCL_Core_BitOps_Ror8(*col_pu32, 2) ^ *col_pu32;
	tmp_u32 = rba_BCL_Blkc_Aes128v21_Xtimes4( tmp_u32 );
	tmp_u32 = rba_BCL_Blkc_Aes128v21_Xtimes4( tmp_u32 );
	*col_pu32 ^= tmp_u32;

	rba_BCL_Blkc_Aes128v21_MixColumn( col_pu32 );
}


static
void rba_BCL_Blkc_Aes128v21_InvMixColumns(
		uint32 state_pau32[4] )
{
	rba_BCL_Blkc_Aes128v21_InvMixColumn( &state_pau32[0] );
	rba_BCL_Blkc_Aes128v21_InvMixColumn( &state_pau32[1] );
	rba_BCL_Blkc_Aes128v21_InvMixColumn( &state_pau32[2] );
	rba_BCL_Blkc_Aes128v21_InvMixColumn( &state_pau32[3] );
}


#endif /* (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1) */

#define rba_BCL_Blkc_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

#if (rba_BCL_CONFIG_Blkc_WITH_CAL == 1)

#define rba_BCL_Blkc_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

const rba_BCL_Blkc_Cal_Descr_st rba_BCL_Blkc_Aes128v21_calDescr_s =
{
	rba_BCL_Cal_MAKE_CAL_DESCR_S( 0x21U, sizeof(rba_BCL_Blkc_Aes128v21_Ctx_st), "Aes128[21]" ),
			(uint8)rba_BCL_Blkc_Aes128v21_BLOCK_LEN,
			(uint8)rba_BCL_Blkc_Aes128v21_KEY_LEN,

	(rba_BCL_Blkc_Cal_Init_pft)NULL_PTR,

	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Blkc_Cal_KeySchedule_pft)&rba_BCL_Blkc_Aes128v21_KeySchedule,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Blkc_Cal_Encrypt_pft)&rba_BCL_Blkc_Aes128v21_Encrypt,
#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Blkc_Cal_Decrypt_pft)&rba_BCL_Blkc_Aes128v21_Decrypt
#endif
};

#define rba_BCL_Blkc_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#endif /* (rba_BCL_CONFIG_Blkc_WITH_CAL == 1) */




/************************************************************
 * Public implementation
 */

#define rba_BCL_Blkc_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
 
void rba_BCL_Blkc_Aes128v21_KeySchedule(
		struct rba_BCL_Blkc_Aes128v21_Ctx_s *ctx_ps,
		const uint8 key_pau8[rba_BCL_Blkc_Aes128v21_KEY_LEN] )
{
	uint32 roundConst_u32 = rba_BCL_Blkc_Aes128v21_FIRST_ROUNDCONST_u32;
	uint32 col_u32;
	uint8 i;


	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &key_pau8[0],	ctx_ps->keySchedule_au32[0] );
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &key_pau8[4],	ctx_ps->keySchedule_au32[1] );
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &key_pau8[8],	ctx_ps->keySchedule_au32[2] );
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &key_pau8[12], ctx_ps->keySchedule_au32[3] );

	col_u32 = ctx_ps->keySchedule_au32[3];
	for( i = 4U; i < 44U; i += 4U )
	{
		col_u32 = rba_BCL_Blkc_Aes128v21_RotSubBytes( col_u32 ) ^ roundConst_u32;
		col_u32 ^= ctx_ps->keySchedule_au32[i - 4U];
		ctx_ps->keySchedule_au32[i] = col_u32;

		col_u32 ^= ctx_ps->keySchedule_au32[i - 3U];
		ctx_ps->keySchedule_au32[i + 1U] = col_u32;
		col_u32 ^= ctx_ps->keySchedule_au32[i - 2U];
		ctx_ps->keySchedule_au32[i + 2U] = col_u32;
		col_u32 ^= ctx_ps->keySchedule_au32[i - 1U];
		ctx_ps->keySchedule_au32[i + 3U] = col_u32;

		roundConst_u32 = rba_BCL_Blkc_Aes128v21_Xtimes( roundConst_u32 );
	}
}


void rba_BCL_Blkc_Aes128v21_Encrypt(
		/* MISRA RULE 16.7 VIOLATION: no const qualifier for Blkc interface consistency */
		struct rba_BCL_Blkc_Aes128v21_Ctx_s *ctx_ps,
		const uint8 plain_pau8[rba_BCL_Blkc_Aes128v21_BLOCK_LEN],
		/*@out@*/ uint8 cipher_pau8[rba_BCL_Blkc_Aes128v21_BLOCK_LEN] )
{
	uint32 temp_au32[ rba_BCL_Blkc_Aes128v21_BLOCK_LEN/4 ];
	uint8 offset;


	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &plain_pau8[0], temp_au32[0] );
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &plain_pau8[4], temp_au32[1] );
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &plain_pau8[8], temp_au32[2] );
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &plain_pau8[12], temp_au32[3] );

	for( offset = 0U; offset < (10U * 4U); offset += 4U )
	{
		rba_BCL_Blkc_Aes128v21_AddRoundKey( temp_au32, &ctx_ps->keySchedule_au32[offset] );
		rba_BCL_Blkc_Aes128v21_SubBytesShiftRows( temp_au32 );
		if( offset != (9U * 4U) )
		{
			rba_BCL_Blkc_Aes128v21_MixColumns( temp_au32 );
		}
	}
	rba_BCL_Blkc_Aes128v21_AddRoundKey( temp_au32, &ctx_ps->keySchedule_au32[offset] );

	/*
	 * convert endianess of resulting cipher text
	 */
	rba_BCL_Core_ENDIAN_H2L_U32_AU8( temp_au32[0], &cipher_pau8[0] );
	rba_BCL_Core_ENDIAN_H2L_U32_AU8( temp_au32[1], &cipher_pau8[4] );
	rba_BCL_Core_ENDIAN_H2L_U32_AU8( temp_au32[2], &cipher_pau8[8] );
	rba_BCL_Core_ENDIAN_H2L_U32_AU8( temp_au32[3], &cipher_pau8[12] );

}



#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)


void rba_BCL_Blkc_Aes128v21_Decrypt(
		/* MISRA RULE 16.7 VIOLATION: no const qualifier for Blkc interface consistency */
		struct rba_BCL_Blkc_Aes128v21_Ctx_s *ctx_ps,
		const uint8 cipher_pau8[rba_BCL_Blkc_Aes128v21_BLOCK_LEN],
		/*@out@*/ uint8 plain_pau8[rba_BCL_Blkc_Aes128v21_BLOCK_LEN] )
{
	uint32 temp_au32[ rba_BCL_Blkc_Aes128v21_BLOCK_LEN/4 ];
	sint8 offset = (10 * 4);	/* last round key */


	/*
	 * read in cipher text
	 */
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &cipher_pau8[0], temp_au32[0] );
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &cipher_pau8[4], temp_au32[1] );
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &cipher_pau8[8], temp_au32[2] );
	rba_BCL_Core_ENDIAN_L2H_AU8_U32( &cipher_pau8[12], temp_au32[3] );

	rba_BCL_Blkc_Aes128v21_AddRoundKey( temp_au32, &ctx_ps->keySchedule_au32[(uint8)offset] );
	for( offset -= 4; offset >= 0; offset -= 4 )
	{
		rba_BCL_Blkc_Aes128v21_InvShiftRowsSubBytes( temp_au32 );
		rba_BCL_Blkc_Aes128v21_AddRoundKey( temp_au32, &ctx_ps->keySchedule_au32[(uint8)offset] );
		if( offset != 0 )
		{
			rba_BCL_Blkc_Aes128v21_InvMixColumns( temp_au32 );
		}
	}

	/*
	 * convert endianess of resulting cipher text
	 */
	rba_BCL_Core_ENDIAN_H2L_U32_AU8( temp_au32[0], &plain_pau8[0] );
	rba_BCL_Core_ENDIAN_H2L_U32_AU8( temp_au32[1], &plain_pau8[4] );
	rba_BCL_Core_ENDIAN_H2L_U32_AU8( temp_au32[2], &plain_pau8[8] );
	rba_BCL_Core_ENDIAN_H2L_U32_AU8( temp_au32[3], &plain_pau8[12] );
}

#endif /* (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1) */

#define rba_BCL_Blkc_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.6.0.0; 0     19.11.2014 BRH4ABT
 *   File updated to BCL v 2.7.0:
 *   Update for Release AR40.6.0.0 of COMP: rba_BCL
 * 
 * AR40.4.2.0; 0     31.03.2014 SSL2ABT
 *   BCL release v2.6.0
 * 
 * AR40.4.1.0; 0     10.03.2014 SSL2ABT
 *   BCL update v2.6.0 pre-release r105
 * 
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
