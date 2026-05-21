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
 * $Name______:rba_BCL_Pkc_Rsa_Pub$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: Rsa_Pub.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief RSA: common functions using the public key.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *	       <robert.szerwinski@de.bosch.com>
 *
 * This file contains all types, constants and interfaces that are common among
 * different mechanisms that use the Rivest-Shamir-Adleman (RSA) transform.
 * Here, only types and functions that need a public key are considered.
 *
 * The notation follows PKCS#1:
 *	- RSA Labs. PKCS#1 v2.1: RSA Cryptography Standard. June 2002.
 *
 * Currently supported are:
 * 	- PKCS#1 RSAVP1 primitive, cf. sect. 5.2.2.
 * 	- Public keys held in #rba_BCL_PkC_Rsa_PubKey_st.
 * 	- Raw RSA public keys, cf. rba_BCL_PkC_Rsa_PubKeyFromRawKey().
 */
#ifndef RBA_BCL_PKC_RSA_PUB_H
#define RBA_BCL_PKC_RSA_PUB_H

#include "rba_BCL_Pkc_GigaEXP.h"
#include "rba_BCL_Pkc_calpkc_core.h"


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Maximum supported length of RSA public exponent, in bytes.
 *
 * This define is set to the maximum length of RSA public exponents, in bytes.
 * Currently, we aim to support F4=2^{16}+1, i.e., three bytes.
 */
#define rba_BCL_PkC_Rsa_MAX_PUBEXP_LEN	3


/*!
 * \brief Number of MPI spaces needed for temporary storage in VP1
 *
 * Number of MPI spaces (each space having at least #rba_BCL_PkC_Mpi_LIMBS_PER_GIGA
 * limbs) needed for temporary storage of VP1 functions.
 */
#define rba_BCL_PkC_Rsa_VP1_TMP_MPI_SPACES	rba_BCL_PkC_GigaEXP_PUB_TMP_MPI_SPACES


/************************************************************
 * Type definitions
 */

/*!
 * \brief RSA public key.
 *
 * This struct encapsulates an RSA public key, cf. sect. 3.1, by simply
 * referring to #uint8 arrays and their respective lengths.
 *
 * This struct must be compatible to #rba_BCL_PkC_Rsa_PubKey_ut. See its definition for
 * further reference.
 */
typedef struct rba_BCL_PkC_Rsa_PubKey_s
{
	/*! Key type, shall be #rba_BCL_PkC_Cal_KEYTYPE_RSA_PUB */
	rba_BCL_PkC_Cal_KeyType_et keyType_e;

	const uint8 *modulus_pau8;				/*!< Pointer to RSA modulus N */
	const uint8 *pubExp_pau8;				/*!< Pointer to RSA public exponent e */

	/*! Length of public exponent at \a pubExp_pau8, in bytes */
	size_t pubExpLen_l;
	/*! Length of modulus N at \a modulus_pau8, in bytes */
	size_t modulusLen_l;
} rba_BCL_PkC_Rsa_PubKey_st;


/*!
 * \brief Abstract RSA public key.
 *
 * This struct encapsulates an RSA public key (n, e) in an abstract way so that
 * specialised versions, e.g., with pre-computed modulus constants, may exist in
 * the future.
 *
 * This struct must be compatible to #rba_BCL_PkC_Cal_PubKey_ut. See its definition for
 * further reference.
 */
typedef union rba_BCL_PkC_Rsa_PubKey_u
{
	/*! Key type, shall be #rba_BCL_PkC_Cal_KEYTYPE_RSA_PUB */
	rba_BCL_PkC_Cal_KeyType_et keyType_e;
	/*! Two-element public key. \a keyType_e shall be
	 *  #rba_BCL_PkC_Cal_KEYTYPE_RSA_PUB */
	rba_BCL_PkC_Rsa_PubKey_st pubKey_s;
} rba_BCL_PkC_Rsa_PubKey_ut;


/*!
 * \brief Context type for RSA VP1 operations.
 *
 * This struct encapsulates the necessary state for RSA VP1 operations.
 * It also includes temporary storage only needed while in a function call.
 */
typedef struct rba_BCL_PkC_Rsa_Vp1Ctx_s
{
	const rba_BCL_PkC_Rsa_PubKey_st *pubKey_ps;			/*!< Pointer to public key */
	rba_BCL_PkC_Mpi_Limb_t *mpiTmpBuf_paL;				/*!< Pointer to temp. buffer */
	rba_BCL_PkC_GigaEXP_PubCtx_st gigaExpCtx_s;			/*!< Exponentiation context */
	uint8 state_u8;								/*!< Current state */
} rba_BCL_PkC_Rsa_Vp1Ctx_st;


/************************************************************
 * Public declarations
 */

#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   
 
/*!
 * \brief Build public key from raw encoding.
 * 	\param[in] rawKeyLen_l		Length of buffer at \a rawKey_pau8 in bytes.
 * 	\param[in] rawKey_pau8		Pointer to raw public key.
 * 	\param[out] pubKey_pu		Pointer to target key.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INVALID	Error: invalid encoding.
 * 	\return #rba_BCL_ERR_BUFSIZE	Error: encoded numbers too big.
 *
 * Fill the public key struct at \a pubKey_pu with the RSA public key expressed
 * by the raw encoding at \a rawKey_pau8.
 *
 * 	- The raw key format is as follows: the first byte encodes the key type, cf.
 * 	  #rba_BCL_PkC_Cal_KeyType_et. Here, it must be equal to #rba_BCL_PkC_Cal_KEYTYPE_RSA_PUB.
 * 	- The following bytes encode the RSA public key:
 * 		-   keyType{1}
 * 		- || modulusLen{2}
 * 		- || pubExpLen{2}
 * 		- || modulus{modulusLen}
 * 		- || pubExp{pubExpLen}.
 *
 * All elements are unsigned integers, encoded in big endian byte order. The
 * length in bytes is denoted by {curly} brackets.
 *
 * The resulting key struct will only be filled with *references* to the
 * public key fields. Thus, the caller shall not change any of the
 * \a rawKeyLen_l at \a rawKey_pau8 when using \a pubKey_pu.
 *
 * - If #rba_BCL_RET_OK is returned, the operation has been successful and the public
 *   key may be used.
 * - If #rba_BCL_ERR_INVALID is returned, the encoding is invalid. The public key at
 *   \a pubKey_pu is invalid.
 * - If #rba_BCL_ERR_BUFSIZE is returned, at least one of the encoded octet strings
 *   is to large to be represented by the currently configured MPI size. The
 *   public key at \a pubKey_pu is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_PubKeyFromRawKey(
		const size_t rawKeyLen_l,
		const uint8 rawKey_pau8[],
		/*@out@*/ rba_BCL_PkC_Rsa_PubKey_ut *pubKey_pu );


/*!
 * \brief Build public key from octet strings.
 * 	\param[in] modulusLen_l		Length of buffer at \a modulus_pau8, in bytes.
 * 	\param[in] modulus_pau8		Pointer to buffer holding the modulus.
 * 	\param[in] pubExpLen_l		Length of buffer at \a pubExp_pau8, in bytes.
 * 	\param[in] pubExp_pau8		Pointer to buffer holding the public exponent.
 * 	\param[out] pubKey_pu		Pointer to public key to be filled.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_BUFSIZE	Error: encoded numbers too big.
 *
 * Fill the public key struct at \a pubKey_pu with the RSA public key expressed
 * by the modulus (N) at \a modulus_pau8 and the public exponent (e) at
 * \a pubExp_pau8.
 *
 * As the public key struct does NOT include any storage, the caller shall keep
 * the contents of the buffers at \a pubExp_pau8 and \a modulus_pau8 constant
 * through out the full public key usage.
 *
 * Both octet strings are most-significant byte first encoding of the respective
 * unsigned integers. Leading zeros are allowed.
 *
 * - If #rba_BCL_RET_OK is returned, the operation has been successful and the public
 *   key may be used.
 * - If #rba_BCL_ERR_BUFSIZE is returned, at least one of the given octet strings is
 *   to large to be represented by the currently configured MPI size. The public
 *   key at \a pubKey_pu is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_PubKeyFromOS(
		const size_t modulusLen_l,
		const uint8 modulus_pau8[],
		const size_t pubExpLen_l,
		const uint8 pubExp_pau8[],
		/*@out@*/ rba_BCL_PkC_Rsa_PubKey_ut *pubKey_pu );


/*!
 * \brief Prepare initialisation of RSA VP1 operation.
 * 	\param[out] ctx_ps		Pointer to context to be initialised
 * 	\param mpiTmpBuf_paL	Pointer to temporary storage.
 * 	\param[in] pubKey_pu	Pointer to public key.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_ERR_INT		Internal (compile time) error occurred.
 * 	\return #rba_BCL_ERR_INVALID		Error: Public key invalid.
 * 	\return #rba_BCL_ERR_UNSUPPORTED	Error: public key (type) unsupported.
 *
 * Initialise RSA public key engine context at \a ctx_ps for use with public key
 * at \a pubKey_pu. This is required once prior to all other functions.
 *
 * The temporary space at \a mpiTmpBuf_paL shall have at least
 * #rba_BCL_PkC_Rsa_VP1_TMP_MPI_SPACES MPI spaces, each #rba_BCL_PkC_Mpi_LIMBS_PER_GIGA limbs
 * long. This buffer will be used when in a VP1 Prepare and Run call. Prior to
 * preparation calls and after running, this space may be used by the caller for
 * its own temporary data.
 *
 * To actually initialise, call rba_BCL_PkC_Rsa_Vp1InitRun() one or more times.
 *
 * Based on configuration, only a limited number of RSA public key types may
 * be supported.
 *
 * - If initialisation was successful, #rba_BCL_RET_OK is returned.
 * - If an internal error happened in the underlying multi-precision arithmetic,
 *   the context is invalid and #rba_BCL_ERR_INT will be returned.
 * - If the public key is invalid, e.g., even modulus or exponent too small,
 *   #rba_BCL_ERR_INVALID will be returned and the context is invalid.
 * - If the public key is unsupported, #rba_BCL_ERR_UNSUPPORTED will be returned
 *   and the context is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_Vp1InitPrepare(
		/*@out@*/ rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[],
		const rba_BCL_PkC_Rsa_PubKey_ut *pubKey_pu );


/*!
 * \brief Do initialisation of RSA VP1 operation.
 * 	\param[in,out] ctx_ps	Pointer to context to be initialised.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Operation still ongoing, call again.
 *
 * Actually compute RSA initialisation. Call this function one or more times,
 * until it returns #rba_BCL_RET_OK.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_Vp1InitRun(
		rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps );


/*!
 * \brief Return modulus size, in bits.
 * 	\param[in] ctx_ps	Pointer to already initialised VP1 context.
 * 	\return Modulus size, in bits.
 *
 * Returns the number of bits of the public modulus set in
 * rba_BCL_PkC_Rsa_Vp1InitPrepare().
 *
 * Initialisation preparation for the context at \a ctx_ps shall be success
 * prior to this call, i.e. it can be used after a single successful call to
 * rba_BCL_PkC_Rsa_Vp1InitPrepare(). If this pre-condition is not met, the result is
 * undefined.
 */
extern
size_t rba_BCL_PkC_Rsa_Vp1GetModulusLenBits(
		const rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps );


/*!
 * \brief Prepare for RSAVP1 run.
 * 	\param[in,out] ctx_ps	Pointer to initialised context.
 * 	\param[in] mpiS_paL		Pointer to signature, a valid GIGA MPI.
 * 	\param mpiM_paL	Pointer to encoded message, an allocated GIGA MPI.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INPUT_LEN	Error: s >= n.
 *
 * Prepare a new RSAVP1 run, using the already initialised context at \a ctx_ps.
 * The input is the signature (MPI) at \a mpiS_paL, and the output will be at
 * \a mpiM_paL. After the computation, it will hold that m = s^e mod n.
 *
 * \a mpiS_paL and \a mpiM_paL may be aliases.
 *
 * This function will only prepare the requested operation. One or more calls to
 * rba_BCL_PkC_Rsa_Vp1DoRun() are needed before the result has been computed.
 *
 * - If successful, #rba_BCL_RET_OK will be returned. Use one or more calls to
 *   rba_BCL_PkC_Rsa_Vp1DoRun() to compute the result.
 * - If the given signature is larger than or equal to the modulus,
 *   #rba_BCL_ERR_INPUT_LEN will be returned and the preparation has failed.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_Vp1DoPrepare(
		rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiS_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiM_paL[] );


/*!
 * \brief Do computation of RSA VP1 operation.
 * 	\param[in,out] ctx_ps	Pointer to prepared context.
 * 	\param[in] mpiS_paL		Pointer to signature, a valid GIGA MPI.
 * 	\param mpiM_paL			Pointer to encoded message, an allocated MPI.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Operation still ongoing, call again.
 *
 * Actually compute RSA VP1. Call this function one or more times, until it
 * returns #rba_BCL_RET_OK.
 *
 * \a mpiS_paL and \a mpiM_paL have to be consistency provided in the call to
 * rba_BCL_PkC_Rsa_Vp1DoPrepare() and each following call to this function.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_Vp1DoRun(
		rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiS_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiM_paL[] );

#define rba_BCL_PkC_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  		

/************************************************************
 * Inline functions
 */

#endif /* RBA_BCL_PKC_RSA_PUB_H */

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
