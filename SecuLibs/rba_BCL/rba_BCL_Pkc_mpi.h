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
 * $Class_____:H$
 * $Name______:rba_BCL_Pkc_mpi$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: mpi.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Multi-precision arithmetic routines.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This header file contains a number of basic routines to manipulate
 * multi-precision integers (MPIs).
 * The used format is quite simple: each MPI is stored as an array of limbs,
 * as unsigned, least-significant limb first (index 0).
 * Limbs are of type #rba_BCL_PkC_Mpi_Limb_t, and the number of limbs is encoded as an
 * #uint16.
 *
 * Typically, all functions assume that operands and results have the same,
 * fixed length. As a convention, the number of limbs is the first parameter
 * of such functions.
 *
 * Note that the functions declared herein are split in more than one
 * translation unit in order to be able to link only what is really necessary.
 */
#ifndef RBA_BCL_PKC_MPI_H
#define RBA_BCL_PKC_MPI_H

#include "rba_BCL_Core_core.h"



/************************************************************
 * Type definitions
 */
#if (rba_BCL_CONFIG_PkC_Mpi_BITS_PER_LIMB == 32)
	/*!
	 * \brief Type for MPI limbs.
	 *
	 * This type represents single precision arithmetic that can be done
	 * natively at the given platform.
	 */
	typedef uint32 rba_BCL_PkC_Mpi_Limb_t;

	/*!
	 * \brief Type for double-sized MPI limbs.
	 *
	 * This type represents double precision arithmetic that can be done
	 * natively at the given platform.
	 */
	typedef rba_BCL_uint64 rba_BCL_PkC_Mpi_DoubleLimb_t;
#else
#  error "Unsupported limb size- fix your config!"
#endif

/*!
 * \brief Context type for ModReduction().
 *
 * This context type encapsulates the state needed for the modular reduction
 * function.
 */
typedef struct rba_BCL_PkC_Mpi_ModReductionCtx_s
{
	sint16 outerLoop_s16;	/*!< Slicing: Current iteration in the outer loop */
	rba_BCL_PkC_Mpi_Limb_t carry_L;	/*!< Slicing: Carry, required in more than one
							slice */
	rba_BCL_PkC_Mpi_Limb_t q_L;		/*!< Slicing: Current quotient, required in more
							than one slice */
	sint16 msbWord_s16;		/*! Most significant word of the modulus */
	uint8 state_u8;		/*!< Slicing: Current state */
} rba_BCL_PkC_Mpi_ModReductionCtx_st;

/*!
 * \brief Context type for the multiplication function.
 *
 * This context type encapsulates the state needed for the multiplication
 * function.
 */
typedef struct rba_BCL_PkC_Mpi_MultiplyCtx_s
{
	uint16 mpiPos_u16;	/*!< Slicing: Current position in the first
						multiplicant */
	uint8 state_u8;		/*!< Slicing: Current state */
} rba_BCL_PkC_Mpi_MultiplyCtx_st;

/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Number of bits per limb.
 *
 * This define represents the number of bits per (unsigned) limb, a quantity
 * that shall always be a multiple of eight.
 */
#define rba_BCL_PkC_Mpi_BITS_PER_LIMB	(rba_BCL_CONFIG_PkC_Mpi_BITS_PER_LIMB)


/*!
 * \brief Number of bits per double limb.
 *
 * This define represents the number of bits per (unsigned) double limb, a
 * quantity that shall always be a multiple of sixteen.
 */
#define rba_BCL_PkC_Mpi_BITS_PER_DOUBLELIMB	(rba_BCL_PkC_Mpi_BITS_PER_LIMB * 2U)


/*!
 * \brief Number of bytes per limb.
 *
 * This define represents the number of bytes per limb.
 */
#define rba_BCL_PkC_Mpi_LIMB_LEN	(rba_BCL_PkC_Mpi_BITS_PER_LIMB / 8U)


/*!
 * \brief Number of limbs per GIGA MPI modulus
 *
 * Number of limbs per GIGA MPI modulus, computed from the configuration
 * settings (a Kconfig choice).
 */
#if (rba_BCL_CONFIG_PkC_Mpi_1024_BITS_PER_GIGA_MODULUS == 1)
#  define rba_BCL_PkC_Mpi_BITS_PER_GIGA_MODULUS		1024U
#elif (rba_BCL_CONFIG_PkC_Mpi_1536_BITS_PER_GIGA_MODULUS == 1)
#  define rba_BCL_PkC_Mpi_BITS_PER_GIGA_MODULUS		1536U
#elif (rba_BCL_CONFIG_PkC_Mpi_2048_BITS_PER_GIGA_MODULUS == 1)
#  define rba_BCL_PkC_Mpi_BITS_PER_GIGA_MODULUS		2048U
#elif (rba_BCL_CONFIG_PkC_Mpi_3072_BITS_PER_GIGA_MODULUS == 1)
#  define rba_BCL_PkC_Mpi_BITS_PER_GIGA_MODULUS		3072U
#else
#  error "Invalid number of bits per GIGA modulus- fix your config!"
#endif


/*!
 * \brief Number of limbs per GIGA MPI modulus
 *
 * This quantity is the maximum number of limbs necessary for a GIGA *modulus*,
 * i.e., a modulus that fits into a GIGA MPI.
 *
 * It depends on the limb size and the (configured) number of bits per GIGA
 * modulus and shall be a multiple of *two* times the limb size (in bits) in
 * order to be able to compute the size of a HALFGIGA modulus correctly.
 *
 * Note that depending on the configured arithmetic, the number of limbs per
 * GIGA MPI may be larger.
 */
#define rba_BCL_PkC_Mpi_LIMBS_PER_GIGA_MODULUS	(rba_BCL_PkC_Mpi_BITS_PER_GIGA_MODULUS \
											/ rba_BCL_PkC_Mpi_BITS_PER_LIMB)


/*!
 * \brief Number of limbs per HALFGIGA MPI modulus
 *
 * This quantity is the maximum number of limbs for a HALFGIGA modulus.
 * It is only used for the Chinese remainder theorem routines for two RSA
 * primes where the RSA modulus is a GIGA MPI.
 */
#define rba_BCL_PkC_Mpi_LIMBS_PER_HALFGIGA_MODULUS (rba_BCL_PkC_Mpi_LIMBS_PER_GIGA_MODULUS / 2U)


/*!
 * \brief Number of limbs per GIGA MPI
 *
 * This quantity is the maximum number of limbs necessary for a GIGA MPI.
 * Note that this may be larger than the GIGA modulus size.
 */
#  define rba_BCL_PkC_Mpi_LIMBS_PER_GIGA	(rba_BCL_PkC_Mpi_LIMBS_PER_GIGA_MODULUS \
									+ (rba_BCL_CONFIG_PkC_Mpi_EXTRA_LIMBS_PER_GIGA))

/*!
 * \brief Number of limbs per HALFGIGA MPI
 *
 * This quantity is the maximum number of limbs necessary for a HALFGIGA MPI.
 * Note that this may be larger than the HALFGIGA modulus size.
 */
#  define rba_BCL_PkC_Mpi_LIMBS_PER_HALFGIGA	(rba_BCL_PkC_Mpi_LIMBS_PER_HALFGIGA_MODULUS \
									+ (rba_BCL_CONFIG_PkC_Mpi_EXTRA_LIMBS_PER_GIGA))



/*!
 * \brief Number of bytes per GIGA MPI modulus.
 *
 * Number of bytes per GIGA MPI *modulus*.
 * Note that the size of a GIGA MPI may be larger.
 */
#define rba_BCL_PkC_Mpi_GIGA_MODULUS_LEN	\
								(rba_BCL_PkC_Mpi_BITS_PER_GIGA_MODULUS / 8U)

/*!
 * \brief Number of bytes per GIGA.
 *
 * Number of bytes per GIGA MPI.
 */
#define rba_BCL_PkC_Mpi_GIGA_LEN		(rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * rba_BCL_PkC_Mpi_LIMB_LEN)


/*!
 * \brief Number of bytes per HALFGIGA MPI modulus.
 *
 * Number of bytes per HALFGIGA MPI *modulus*.
 * Note that the size of a HALFGIGA MPI may be larger.
 */
#define rba_BCL_PkC_Mpi_HALFGIGA_MODULUS_LEN	\
								(rba_BCL_PkC_Mpi_GIGA_MODULUS_LEN / 2U)

/*!
 * \brief Maximum value of one Limb
 *
 * Maximum value of one Limb
 */
#define rba_BCL_PkC_Mpi_LIMB_MAX (~(rba_BCL_PkC_Mpi_Limb_t)0)


/*!
 * \brief Extract bit from MPI
 *
 * Return the \a bitNo's bit of \a mpiSrc_paL, where the LSB is referred to as
 * bit zero. The return value will be of type #rba_BCL_PkC_Mpi_Limb_t.
 * This macro does *not* include any bounds check on \a bitNo wrt. to the given
 * \a mpiSrc_paL.
 */
/*
 * FIXME: this should be done more efficiently using masks; but we may currently
 * assume that the compiler knows how to handle divisions by a power of two...
 */
#define rba_BCL_PkC_Mpi_EXTRACT_BIT( bitNo, mpiSrc_paL)					\
		(((mpiSrc_paL)[(bitNo) / rba_BCL_PkC_Mpi_BITS_PER_LIMB]			\
			>> ((bitNo) % rba_BCL_PkC_Mpi_BITS_PER_LIMB)) & 1U)


/*!
 * \brief Extracts high part of double limb
 *
 * Return the high part of the double limb mpiSrc_aL as a double limb.
 */
#define rba_BCL_PkC_Mpi_HI_DOUBLELIMB( mpiSrc_aL ) (rba_BCL_PkC_Mpi_DoubleLimb_t) ( ( ( mpiSrc_aL ) >> rba_BCL_PkC_Mpi_BITS_PER_LIMB ) & (rba_BCL_PkC_Mpi_DoubleLimb_t)rba_BCL_PkC_Mpi_LIMB_MAX )


/*!
 * \brief Extracts low part of double limb
 *
 * Return the low part of the double limb mpiSrc_aL as a double limb.
 */
#define rba_BCL_PkC_Mpi_LO_DOUBLELIMB( mpiSrc_aL ) (rba_BCL_PkC_Mpi_DoubleLimb_t)( ( mpiSrc_aL ) & (rba_BCL_PkC_Mpi_DoubleLimb_t)rba_BCL_PkC_Mpi_LIMB_MAX )


/*** Shortcut macros for selected functions -------------------------------***/

/*!
 * \brief Zero-extend MPI.
 * 	\param[in] maxLimbs_u16	Number of limbs to be used.
 * 	\param[in] limbs_u16	Number of limbs already valid.
 * 	\param[in] mpiDst_paL	Pointer to destination MPI.
 *
 * Zero-extend the MPI at \a mpiDst_paL (having \a limbs_u16 valid limbs) so
 * that \a maxLimbs_u16 limbs are valid after the call.
 * I.e., set the most-significant (\a maxLimbs_u16 - \a limbs_u16) limbs to
 * zero.
 *
 * Note: this is a shortcut to rba_BCL_PkC_Mpi_FromU8() with changed array indices.
 */
#define rba_BCL_PkC_Mpi_ZeroExtend( maxLimbs_u16, limbs_u16, mpiDst_paL )			\
	rba_BCL_PkC_Mpi_FromU8(((maxLimbs_u16)-(limbs_u16)), 0U, &(mpiDst_paL)[limbs_u16])


/*!
 * \brief Set MPI to zero.
 * 	\param[in] limbs_u16	Number of limbs in Dst.
 * 	\param[out] mpiDst_paL	Pointer to destination MPI (\a limbs_u16 limbs).
 *
 * Set the least-significant \a limbs_u16 limbs of the MPI at \a mpiDst_paL
 * to (#rba_BCL_PkC_Mpi_Limb_t)0.
 *
 * Note: this is a shortcut to rba_BCL_PkC_Mpi_FromU8().
 */
#define rba_BCL_PkC_Mpi_FromZero(limbs_u16, mpiDst_paL)			\
	rba_BCL_PkC_Mpi_FromU8((limbs_u16), 0U, (mpiDst_paL))


/*!
 * \brief Compare MPI with zero.
 * 	\param[in] limbs_u16	Number of limbs in A.
 * 	\param[in] mpiA_paL		Pointer to MPI (\a limbs_u16 limbs).
 * 	\return 0					Iff A == 0.
 * 	\return Positive integer	Iff A > 0.
 *
 * Compare the MPI at \a mpiA_paL with zero, and return:
 * 		- 0 if A equals B,
 * 		- a positive integer if A is strictly higher than B.
 *
 * The underlying implementation will NOT leak any information about A in the
 * time domain.
 *
 * Furthermore, it assumes that int(#FALSE)==0 and int(#TRUE)==1.
 *
 * Note: this is a shortcut to rba_BCL_PkC_Mpi_CompareU8().
 */
#define rba_BCL_PkC_Mpi_CompareZero(limbs_u16, mpiA_paL)		\
	rba_BCL_PkC_Mpi_CompareU8((limbs_u16), (mpiA_paL), (uint8)0x00)

/************************************************************
 * Public declarations
 */

#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   
 
/*!
 * \brief Copy MPI.
 * 	\param[in] limbs_u16	Number of limbs in Src and Dst.
 * 	\param[in] mpiSrc_paL	Pointer to source MPI (\a limbs_u16 limbs).
 * 	\param[out] mpiDst_paL	Pointer to destination MPI (\a limbs_u16 limbs).
 *
 * Copy \a limbs_u16 limbs of MPI at \a mpiSrc_paL to MPI at \a mpiDst_paL.
 *
 * \a mpiSrc_paL and \a mpiDst_paL may be aliases.
 */
extern
void rba_BCL_PkC_Mpi_FromMpi(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] );


/*!
 * \brief Set MPI to #uint8 value.
 * 	\param[in] limbs_u16	Number of limbs in Dst.
 * 	\param[in] src_u8		Source value.
 * 	\param[out] mpiDst_paL	Pointer to destination MPI (\a limbs_u16 limbs).
 *
 * Set MPI at \a mpiDst_paL to the value \a src_u8, i.e., set the
 * least-significant limb to \a src_u8 and zero-out the remaining limbs.
 *
 * \a limbs_u16 is required to be at least one.
 */
extern
void rba_BCL_PkC_Mpi_FromU8(
		const uint16 limbs_u16,
		const uint8 src_u8,
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] );


/*!
 * \brief Return length of MPI value in bits.
 * 	\param[in] limbs_u16	Number of limbs in Src.
 * 	\param[in] mpiSrc_paL	Pointer to source MPI (\a limbs_u16 limbs).
 * 	\return					Number of bits in Src.
 *
 * Return the minimum number of bits that are needed to encode the value at
 * \a mpiSrc_paL. That is, return the number of bits needed without leading
 * zeros.
 *
 * The underlying implementation will leak the result in the time domain.
 * However, it will NOT leak information about any bit other than the most
 * significant one.
 *
 * \a limbs_u16 is required to be at least one.
 */
extern
uint16 rba_BCL_PkC_Mpi_GetLenBits(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[] );


/*!
 * \brief Return length of MPI value in bytes.
 * 	\param[in] limbs_u16	Number of limbs in Src.
 * 	\param[in] mpiSrc_paL	Pointer to source MPI (\a limbs_u16 limbs).
 * 	\return					Number of bytes in Src.
 *
 * Return the minimum number of bytes that are needed to encode the value at
 * \a mpiSrc_paL. That is, return the number of bytes needed without leading
 * zero bytes.
 *
 * The underlying implementation will leak the result in the time domain.
 * However, it will NOT leak information about any bit other than the most
 * significant one.
 *
 * \a limbs_u16 is required to be at least one.
 */
extern
uint16 rba_BCL_PkC_Mpi_GetLen(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[] );


/*!
 * \brief Return length of MPI value in limbs.
 * 	\param[in] limbs_u16	Number of limbs in Src.
 * 	\param[in] mpiSrc_paL	Pointer to source MPI (\a limbs_u16 limbs).
 * 	\return					Number of bytes in Src.
 *
 * Return the minimum number of limbs that are needed to encode the value at
 * \a mpiSrc_paL. That is, return the number of limbs needed without leading
 * zero limbs.
 *
 * The underlying implementation will leak the result in the time domain.
 * However, it will NOT leak information about any bit other than the most
 * significant one.
 *
 * \a limbs_u16 is required to be at least one.
 */
extern
uint16 rba_BCL_PkC_Mpi_GetLenLimbs(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[] );


/*!
 * \brief Compare MPIs.
 * 	\param[in] limbs_u16	Number of limbs in A and B.
 * 	\param[in] mpiA_paL		Pointer to first MPI (\a limbs_u16 limbs).
 * 	\param[in] mpiB_paL		Pointer to second MPI (\a limbs_u16 limbs).
 * 	\return Negative integer	Iff A < B.
 * 	\return 0					Iff A == B.
 * 	\return Positive integer	Iff A > B.
 *
 * Compare the two MPIs at \a mpiA_paL and \a mpiB_paL, and return:
 * 		- A negative integer if A is strictly smaller than B,
 * 		- 0 if A equals B,
 * 		- a positive integer if A is strictly higher than B.
 *
 * The underlying implementation will NOT leak any information about A or B in
 * the time domain.
 *
 * Furthermore, it assumes that int(FALSE)==0 and int(TRUE)==1.
 */
extern
int rba_BCL_PkC_Mpi_Compare(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiA_paL[],
		const rba_BCL_PkC_Mpi_Limb_t mpiB_paL[] );


/*!
 * \brief Compare MPI with #uint8.
 * 	\param[in] limbs_u16	Number of limbs in A.
 * 	\param[in] mpiA_paL		Pointer to MPI (\a limbs_u16 limbs).
 * 	\param[in] b_u8			#uint8 value.
 * 	\return Negative integer	Iff A < B.
 * 	\return 0					Iff A == B.
 * 	\return Positive integer	Iff A > B.
 *
 * Compare the MPI at \a mpiA_paL with the #uint8 value \a b_u8, and return:
 * 		- A negative integer if A is strictly smaller than B,
 * 		- 0 if A equals B,
 * 		- a positive integer if A is strictly higher than B.
 *
 * The underlying implementation will NOT leak any information about A or B in
 * the time domain.
 *
 * Furthermore, it assumes that int(FALSE)==0 and int(TRUE)==1.
 */
extern
int rba_BCL_PkC_Mpi_CompareU8(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiA_paL[],
		const uint8 b_u8 );


/*!
 * \brief Subtract MPI.
 * 	\param[in] limbs_u16	Number of limbs in M, S, D.
 * 	\param[in] mpiM_paL		Pointer to minuend (\a limbs_u16 limbs).
 * 	\param[in] mpiS_paL		Pointer to subtrahend (\a limbs_u16 limbs).
 * 	\param[out] mpiD_paL	Pointer to difference (\a limbs_u16 limbs).
 * 	\return					Borrow bit of the subtraction.
 *
 * Subtract the MPI at \a mpiS_paL from the MPI at \a mpiM_paL, and store the
 * least-significant \a limbs_u16 of the result at \a mpiD_paL.
 * Return the borrow limb.
 *
 * I.e., if M >= S, D will be M-S, and borrow 0.
 * Otherwise, D will be M-S in one's complement, and borrow=1. That is, D is
 * negative and thus encoded invalidly.
 *
 * \a limbs_u16 is required to be at least one.
 *
 * \a mpiM_paL and \a mpiD_paL may be aliases.
 */
extern
rba_BCL_PkC_Mpi_Limb_t rba_BCL_PkC_Mpi_Subtract(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiM_paL[],
		const rba_BCL_PkC_Mpi_Limb_t mpiS_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiD_paL[] );


/*!
 * \brief Shift left MPI by one bit.
 * 	\param[in] limbs_u16	Number of limbs in Src and Dst.
 * 	\param[in] mpiSrc_paL	Pointer to source MPI (\a limbs_u16 limbs).
 * 	\param[out] mpiDst_paL	Pointer to destination MPI (\a limbs_u16 limbs).
 * 	\return					Carry limb.
 *
 * Shift left MPI at \a mpiSrc_paL by one bit, and store the \a limbs_u16
 * least-significant limbs of the result at \a mpiDst_paL.
 * Return the most-significant bit of the source, i.e., the carry.
 *
 * Note that "shift left" is meant wrt. the MPI encoding, and not the array
 * indices. I.e., this operation is equivalent to multiply Src by two.
 *
 * \a limbs_u16 is required to be at least one.
 *
 * \a mpiSrc_paL and \a mpiDst_paL may be aliases.
 */
extern
rba_BCL_PkC_Mpi_Limb_t rba_BCL_PkC_Mpi_ShiftLeft1(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] );


/*!
 * \brief Convert octet string to MPI.
 * 	\param[in] limbs_u16	Number of limbs in Dst.
 * 	\param[in] octetsLen_l	Length of buffer at \a octets_pau8 in bytes.
 * 	\param[in] octets_pau8	Pointer to input buffer.
 * 	\param[out] mpiDst_paL	Pointer to destination MPI (\a limbs_u16 limbs).
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INPUT_LEN	Error: the encoded number won't fit.
 *
 * Convert the octet string at \a octets_pau8, having length \a octetsLen_l, to
 * the MPI at \a mpiDst_paL.
 *
 * Here, it is assumed that the octets store an unsigned integer, byte-wise,
 * most-significant byte first.
 *
 * 	- If the conversion is successful, #rba_BCL_RET_OK will be returned.
 * 	- If the number encoded at \a octets_pau8 does not fit into the target MPI,
 * 	  #rba_BCL_ERR_INPUT_LEN will be returned and the call has failed.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Mpi_FromOS(
		const uint16 limbs_u16,
		const size_t octetsLen_l,
		const uint8 octets_pau8[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] );


/*!
 * \brief Convert MPI to octet string.
 * 	\param[in] limbs_u16		Number of limbs in Src.
 * 	\param[in] mpiSrc_paL		Pointer to source MPI (\a limbs_u16 limbs).
 * 	\param[in] octetsLen_l		Size of buffer at \a octets_pau8 in bytes.
 * 	\param[out] octets_pau8		Pointer to result buffer.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_BUFSIZE	Error: the provided output buffer is too small.
 *
 * Convert the MPI at \a mpiSrc_paL to an octet string, to be stored
 * at \a octets_pau8. The output will be right-aligned into \a octets_pau8, and
 * leading zeros will be added if necessary.
 *
 * Here, it is assumed that the octets store an unsigned integer, byte-wise,
 * most-significant byte first.
 *
 * 	- If the conversion is successful, #rba_BCL_RET_OK will be returned.
 * 	- If the target buffer is too small to hold the encoding of the MPI,
 * 	  #rba_BCL_ERR_BUFSIZE will be returned and the call has failed.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Mpi_ToOS(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		const size_t octetsLen_l,
		/*@out@*/ uint8 octets_pau8[] );



/*!
 * \brief Shift right MPI by one bit.
 * 	\param[in] limbs_u16	Number of limbs in Src and Dst.
 * 	\param[in] mpiSrc_paL	Pointer to source MPI (\a limbs_u16 limbs).
 * 	\param[out] mpiDst_paL	Pointer to destination MPI (\a limbs_u16 limbs).
 * 	\return					Carry limb.
 *
 * Shift right MPI at \a mpiSrc_paL by one bit, and store the the result at
 * \a mpiDst_paL.
 * Return the least-significant bit of the source, i.e., the carry.
 *
 * Note that "shift right" is meant wrt. the MPI encoding, and not the array
 * indices. I.e., this operation is equivalent to (integer) dividing Src by two.
 *
 * \a limbs_u16 is required to be at least one.
 *
 * \a mpiSrc_paL and \a mpiDst_paL may be aliases.
 *
 * This routine is part of the MPI1 routines.
 */
extern
rba_BCL_PkC_Mpi_Limb_t rba_BCL_PkC_Mpi_ShiftRight1(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] );


/*!
 * \brief Invert and negate a single limb modulo r.
 * 	\param[in] a_L	Input limb, must be odd.
 * 	\return			-a^{-1} mod r, a single limb.
 *
 * Compute -a^{-1} mod r for a single, odd limb a, where r is the number of
 * unsigned values that can be encoded in a single (unsigned) limb.
 * For invalid inputs, i.e. even a, the result is undefined.
 *
 * This implementation is a variant of the algorithm in figure 2.18 of [Dhe99].
 * Its timing depends on the input and is therefore *not* side-channel safe.
 *
 * This routine is part of the MPI2 routines.
 */
extern
rba_BCL_PkC_Mpi_Limb_t rba_BCL_PkC_Mpi_InvNegModR(
		const rba_BCL_PkC_Mpi_Limb_t a_L );


/*!
 * \brief Prepare for a modular reduction of a GIGA MPI.
 * 	\param[in,out] ctx_ps	Pointer to valid context.
 * 	\param[in] n_u16		Number of limbs in mpiN_paL (modulus).
 * 	\param[in] mpiN_paL		Pointer to the modulus.
 * 	\param[in] limbs_u16	Number of limbs of the input MPI.
 *
 * Prepare the contect for a new modular reduction. This function sets the
 * counter for the outer loop.
 *
 * This routine is part of the MPI3 routines.
 */
extern
void rba_BCL_PkC_Mpi_ModReductionPrepare(
		rba_BCL_PkC_Mpi_ModReductionCtx_st *ctx_ps,
		const uint16 n_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiN_paL[],
		const uint16 limbs_u16 );


/*!
 * \brief Reduce a GIGA MPI with a given modulus.
 * 	\param[in,out] ctx_ps	Pointer to valid context.
 * 	\param[in] mpiN_paL				Pointer to the modulus, used for the reduction.
 * 	\param[in,out] mpiSrcDst_paL	Pointer to Src and Dst MPI (\a limbs_u16 limbs).
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing, call again.
 * 	\return #rba_BCL_ERR_STATE	Error: in wrong state for this call.
 *
 * Compute the reduction of a GIGA MPI Src with a given modulus N in \a mpiN_paL:
 * Dst = Src mod N.
 * The Src MPI must be != 0. The Src must be lower than the modulus^2!
 *
 * This implementation is a variant of the algorithm 14.20 from the
 * Handbook of Applied Cryptography (HAC).
 *
 * This routine is part of the MPI3 routines.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Mpi_ModReductionRun(
		rba_BCL_PkC_Mpi_ModReductionCtx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiN_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiSrcDst_paL[] );


/*!
 * \brief Add MPI.
 * 	\param[in] limbsM_u16	Number of limbs in M and D.
 * 	\param[in] mpiM_paL		Pointer to first summands a (\a limbs_u16 limbs).
 * 	\param[in] limbsS_u16	Number of limbs in S.
 * 	\param[in] mpiS_paL		Pointer to second summands (\a limbs_u16 limbs).
 * 	\param[out] mpiD_paL	Pointer to sum (\a limbs_u16 limbs).
 * 	\return					Carry bit of the addition.
 *
 * Add the MPI at \a mpiS_paL with the MPI at \a mpiM_paL, and store the
 * least-significant \a limbs_u16 of the result at \a mpiD_paL.
 * Return the carry limb. The number of limbs in \a mpiS_paL can be smaller
 * than in \a mpiM_paL.
 *
 * \a limbs_u16 is required to be at least one.
 *
 * \a mpiM_paL and \a mpiD_paL may be aliases.
 *
 * This routine is part of the MPI3 routines.
 */
extern
rba_BCL_PkC_Mpi_Limb_t rba_BCL_PkC_Mpi_AddDynamic(
		const uint16 limbsM_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiM_paL[],
		const uint16 limbsS_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiS_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiD_paL[] );


/*!
 * \brief Prepare for the multiplication of two MPIs.
 * 	\param[in,out] ctx_ps	Pointer to valid context.
 *
 * Prepare the context for the multiplication of two MPIs.
 *
 * This routine is part of the MPI3 routines.
 */
extern
void rba_BCL_PkC_Mpi_MultiplyPrepare(
		rba_BCL_PkC_Mpi_MultiplyCtx_st *ctx_ps );

/*!
 * \brief Multiply two MPI.
 * 	\param[in,out] ctx_ps	Pointer to valid context.
 * 	\param[in] limbs_u16	Number of limbs in M and S.
 * 	\param[in] mpiM_paL		Pointer to first multiplicand a (\a limbs_u16 limbs).
 * 	\param[in] mpiS_paL		Pointer to second multiplicand (\a limbs_u16 limbs).
 * 	\param[out] mpiD_paL	Pointer to product (\a limbs_u16 * 2 limbs).
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing, call again.
 * 	\return #rba_BCL_ERR_STATE	Error: in wrong state for this call.
 *
 * Multiply the MPI at \a mpiS_paL with the MPI at \a mpiM_paL, and store the
 * the result at \a mpiD_paL.
 *
 * \a mpiM_paL, \a mpiS_paL and \a mpiD_paL may NOT be aliases!
 *
 * This routine is part of the MPI3 routines.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Mpi_MultiplyRun(
		rba_BCL_PkC_Mpi_MultiplyCtx_st *ctx_ps,
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiM_paL[],
		const rba_BCL_PkC_Mpi_Limb_t mpiS_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiD_paL[] );
		
#define rba_BCL_PkC_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  		

/************************************************************
 * Inline functions
 */


#endif /* RBA_BCL_PKC_MPI_H */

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
 * $
 **********************************************************************************************************************
</BASDKey>
*/