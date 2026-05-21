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
 * $Name______:rba_BCL_Pkc_Rsa_Priv$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: Rsa_Priv.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief RSA: common functions using the private key.
 *
 * \author Christoph Poepper, ESCRYPT GmbH
 *         <christoph.poepper@escrypt.com>
 *
 * This file contains all types, constants and interfaces that are common among
 * different mechanisms that use the Rivest-Shamir-Adleman (RSA) transform.
 * Here, only types and functions that need a private key are considered.
 *
 * The notation follows PKCS#1:
 *	- RSA Labs. PKCS#1 v2.1: RSA Cryptography Standard. June 2002.
 *
 * Supported are:
 * 	- PKCS#1 RSASP1 primitive, cf. sect. 5.2.1.
 * 	- PKCS#1 RSADP primitive, cf. sect. 5.1.2
 *
 * \note Currently, there is no difference between RSASP1 and RSADP.
 */
#ifndef RBA_BCL_PKC_RSA_PRIV_H
#define RBA_BCL_PKC_RSA_PRIV_H

#include "rba_BCL_Pkc_GigaEXP.h"
#include "rba_BCL_Pkc_calpkc_core.h"


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Number of MPI spaces needed for temporary storage in SP1
 *
 * Number of MPI spaces (each space having at least #rba_BCL_PkC_Mpi_LIMBS_PER_GIGA
 * limbs) needed for temporary storage of SP1 functions.
 */
#define rba_BCL_PkC_Rsa_SP1_TMP_MPI_SPACES	rba_BCL_PkC_GigaEXP_PRIV_TMP_MPI_SPACES


/************************************************************
 * Type definitions
 */

/*!
 * \brief RSA private key for CRT.
 *
 * This struct encapsulates an RSA private key in a *subset* of the values
 * defined for CRT in sect. 3.2 item 2. We leave out the modulus N as it is
 * *not* needed to compute the CRT.
 *
 * This struct must be compatible to #rba_BCL_PkC_Cal_PrivKey_ut. See its definition for
 * further reference.
 */
typedef struct rba_BCL_PkC_Rsa_CrtPrivKey_s
{
	/*! Key type, shall be #rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV */
	rba_BCL_PkC_Cal_KeyType_et keyType_e;

	const uint8 *primeP_pau8;	/*!< Pointer to RSA modulus P */
	const uint8 *primeQ_pau8;	/*!< Pointer to RSA modulus Q */
	const uint8 *privExpP_pau8;	/*!< Pointer to exponentdP = d mod p */
	const uint8 *privExpQ_pau8;	/*!< Pointer to exponent dQ = d mod q */
	const uint8 *qInv_pau8;		/*!< Pointer to CRT coefficient q^{-1} mod p,
									 aka qInv  */

	/*! Length of modulus N at \a modulus_pau8, in bytes */
	size_t primePLen_l;
	/*! Length of modulus N at \a modulus_pau8, in bytes */
	size_t primeQLen_l;
	/*! Length of modulus N at \a modulus_pau8, in bytes */
	size_t privExpPLen_l;
	/*! Length of modulus N at \a modulus_pau8, in bytes */
	size_t privExpQLen_l;
	/*! Length of CRT coefficient qInv, in bytes */
	size_t qInvLen_l;
} rba_BCL_PkC_Rsa_CrtPrivKey_st;

/*!
 * \brief RSA private key.
 *
 * This struct encapsulates an RSA private key: one GIGA MPI value for the
 * modulus and one #uint8 array for the private exponent, cf. sect. 3.2 item 1.
 *
 * This struct must be compatible to #rba_BCL_PkC_Cal_PrivKey_ut. See its definition for
 * further reference.
 */
typedef struct rba_BCL_PkC_Rsa_PrivKey_s
{
	/*! Key type, shall be #rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV */
	rba_BCL_PkC_Cal_KeyType_et keyType_e;

	const uint8 *modulus_pau8;		/*!< Pointer to RSA modulus N */
	const uint8 *privExp_pau8; 		/*!< Pointer to RSA private exponent e */

	/*! Length of private exponent at \a privExp_pau8, in bytes */
	size_t privExpLen_l;
	/*! Length of modulus N at \a modulus_pau8, in bytes */
	size_t modulusLen_l;
} rba_BCL_PkC_Rsa_PrivKey_st;


/*!
 * \brief Abstract RSA private key.
 *
 * This struct encapsulates an RSA private key in either (N, d),
 * cf. #rba_BCL_PkC_Rsa_PrivKey_st, or a set needed for CRT, cf. #rba_BCL_PkC_Rsa_CrtPrivKey_st.
 *
 * This struct must be compatible to #rba_BCL_PkC_Cal_PrivKey_ut. See its definition for
 * further reference.
 */
typedef union rba_BCL_PkC_Rsa_PrivKey_u
{
	/*! Key type, shall be one of #rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV
		or #rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV */
	rba_BCL_PkC_Cal_KeyType_et keyType_e;
	/*! CRT private key. */
	rba_BCL_PkC_Rsa_CrtPrivKey_st crtPrivKey_s;
	/*! Two-element private key. */
	rba_BCL_PkC_Rsa_PrivKey_st privKey_s;
} rba_BCL_PkC_Rsa_PrivKey_ut;


/*!
 * \brief Context type for RSA SP1 operations.
 *
 * This struct encapsulates the necessary state for RSA SP1 operations.
 * It also includes temporary storage only needed while in a function call.
 */
typedef struct rba_BCL_PkC_Rsa_Sp1Ctx_s
{
	const rba_BCL_PkC_Rsa_PrivKey_ut *privKey_pu;		/*!< Pointer to private key */
	rba_BCL_PkC_Mpi_Limb_t *mpiTmpBuf_paL;				/*!< Pointer to temp. buffer */
	rba_BCL_PkC_GigaEXP_PrivCtx_st gigaExpCtx_s;		/*!< Exponentiation context */
#if (rba_BCL_CONFIG_PkC_USE_GigaCrtEXP)
	/*! First CRT coefficient q^{-1} mod p, aka qInv */
	rba_BCL_PkC_Mpi_Limb_t qInv_aL[rba_BCL_PkC_Mpi_LIMBS_PER_HALFGIGA];
#endif
} rba_BCL_PkC_Rsa_Sp1Ctx_st;


/************************************************************
 * Public declarations
 */
 
#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   

/*!
 * \brief Build private key from raw encoding.
 * 	\param[in] rawKeyLen_l		Length of buffer at \a rawKey_pau8 in bytes.
 * 	\param[in] rawKey_pau8		Pointer to raw private key.
 * 	\param[out] privKey_pu		Pointer to target key.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INVALID	Error: invalid encoding.
 * 	\return #rba_BCL_ERR_BUFSIZE	Error: encoded numbers too big.
 *
 * Fill the private key at \a privKey_pu with the RSA private
 * key expressed by the raw encoding at \a rawKey_pau8.
 *
 * The raw key format is as follows: the first byte encodes
 * the key type, cf. #rba_BCL_PkC_Cal_KeyType_et. Here, it must be
 * equal to #rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV or #rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV.
 * The following bytes encode the RSA private key.
 * For the first case, #rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV:
 *		   keyType{1}
 * 		|| modulusLen{2}
 * 		|| exponentLen{2}
 * 		|| modulus{modulusLen}
 * 		|| privExp{exponentLen}.
 *
 * For the second case, #rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV:
 * 		   keyType{1}
 * 		|| primePLen{2}
 * 		|| primeQLen{2}
 * 		|| exponentPLen{2}
 * 		|| exponentQLen{2}
 * 		|| pqInvLen{2}
 * 		|| primeP{primePLen}
 * 		|| primeQ{primeQLen}
 * 		|| privExpP{exponentPLen}
 * 		|| privExpQ{exponentQLen}
 * 		|| qInvP{qInvLen}.
 *
 * All elements are unsigned integers, encoded in big endian
 * byte order. The length in bytes is denoted by {curly}
 * brackets.
 *
 * - If #rba_BCL_RET_OK is returned, the operation has been successful
 *   and the private key may be used.
 * - If #rba_BCL_ERR_INVALID is returned, the encoding is invalid.
 * 	 The private key at \a privKey_pu is invalid.
 * - If #rba_BCL_ERR_BUFSIZE is returned, at least one of the encoded
 *   octet strings is to large to be represented by the currently
 *   configured MPI size. The private key at \a privKey_pu is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_PrivKeyFromRawKey(
		const size_t rawKeyLen_l,
		const uint8 rawKey_pau8[],
		rba_BCL_PkC_Rsa_PrivKey_ut *privKey_pu );


/*!
 * \brief Build private key from octet strings.
 * 	\param[in] primePLen_l		Length of buffer at \a primeP_pau8, in bytes.
 * 	\param[in] primeP_pau8		Pointer to buffer holding the prime p.
 * 	\param[in] primeQLen_l		Length of buffer at \a primeQ_pau8, in bytes.
 * 	\param[in] primeQ_pau8		Pointer to buffer holding the prime q.
 * 	\param[in] privExpPLen_l	Length of buffer at \a privExpP_pau8, in bytes.
 * 	\param[in] privExpP_pau8	Pointer to buffer holding the private
								exponent dP.
 * 	\param[in] privExpQLen_l	Length of buffer at \a privExpQ_pau8, in bytes.
 * 	\param[in] privExpQ_pau8	Pointer to buffer holding the private
								exponent dQ.
 * 	\param[in] qInvLen_l		Length of buffer at \a qInv_pau8, in bytes.
 * 	\param[in] qInv_pau8		Pointer to buffer holding the value of qInv.
 * 	\param[out] privKey_pu		Pointer to private key to be filled.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_BUFSIZE	Error: encoded numbers too big.
 *
 * Fill the private key at \a privKey_ps with the RSA private
 * key expressed by the two primes p and q, the two private
 * exponents dP and dQ and the value of qInv.
 * All octet strings are most-significant byte first encoding of
 * the respective unsigned integers. Leading zeros are allowed.
 *
 * - If #rba_BCL_RET_OK is returned, the operation has been successful
 *   and the private key may be used.
 * - If #rba_BCL_ERR_BUFSIZE is returned, at least one of the given
 *   octet strings is to large to be represented by the currently
 *   configured MPI size. The private key at \a privKey_pu is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_CrtPrivKeyFromOS(
		const size_t primePLen_l,
		const uint8 primeP_pau8[],
		const size_t primeQLen_l,
		const uint8 primeQ_pau8[],
		const size_t privExpPLen_l,
		const uint8 privExpP_pau8[],
		const size_t privExpQLen_l,
		const uint8 privExpQ_pau8[],
		const size_t qInvLen_l,
		const uint8 qInv_pau8[],
		rba_BCL_PkC_Rsa_PrivKey_ut *privKey_pu );

/*!
 * \brief Build private key from octet strings.
 * 	\param[in] modulusLen_l		Length of buffer at \a modulus_pau8, in bytes.
 * 	\param[in] modulus_pau8		Pointer to buffer holding the modulus.
 * 	\param[in] privExpLen_l		Length of buffer at \a privExp_pau8, in bytes.
 * 	\param[in] privExp_pau8		Pointer to buffer holding the private exponent.
 * 	\param[out] privKey_pu		Pointer to private key to be filled.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_BUFSIZE	Error: encoded numbers too big.
 *
 * Fill the private key at \a privKey_ps with the RSA private
 * key expressed by the modulus (n) at \a modulus_pau8 and the private
 * exponent (d) at \a privExp_pau8.
 * Both octet strings are most-significant byte first encoding of
 * the respective unsigned integers. Leading zeros are allowed.
 *
 * - If #rba_BCL_RET_OK is returned, the operation has been successful
 *   and the private key may be used.
 * - If #rba_BCL_ERR_BUFSIZE is returned, at least one of the given
 *   octet strings is to large to be represented by the currently
 *   configured MPI size. The private key at \a privKey_pu is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_PrivKeyFromOS(
		const size_t modulusLen_l,
		const uint8 modulus_pau8[],
		const size_t privExpLen_l,
		const uint8 privExp_pau8[],
		rba_BCL_PkC_Rsa_PrivKey_ut *privKey_pu );


/*!
 * \brief Prepare initialisation of RSA SP1 operation.
 * 	\param[out] ctx_ps		Pointer to context to be initialised
 * 	\param mpiTmpBuf_paL	Pointer to temporary storage.
 * 	\param[in] privKey_pu	Pointer to private key.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_ERR_INT		Internal (compile time) error occurred.
 * 	\return #rba_BCL_ERR_INVALID		Error: Private key invalid.
 * 	\return #rba_BCL_ERR_UNSUPPORTED	Error: Private key (type) unsupported.
 *
 * Initialise RSA private key engine context at \a ctx_ps for use with private
 * key at \a privKey_pu. This is required once prior to all other functions.
 *
 * The temporary space at \a mpiTmpBuf_paL shall have at least
 * #rba_BCL_PkC_Rsa_SP1_TMP_MPI_SPACES MPI spaces, each #rba_BCL_PkC_Mpi_LIMBS_PER_GIGA limbs
 * long. This buffer will be used when in a SP1 Prepare and Run call. Prior to
 * preparation calls and after running, this space may be used by the caller for
 * its own temporary data.
 *
 * To actually initialise, call rba_BCL_PkC_Rsa_Sp1InitRun() one or more times.
 *
 * Based on configuration, only a limited number of RSA private key types may
 * be supported.
 *
 * - If initialisation was successful, #rba_BCL_RET_OK is returned.
 * - If an internal error happened in the underlying multi-precision arithmetic,
 *   the context is invalid and #rba_BCL_ERR_INT will be returned.
 * - If the private key is invalid, e.g., even modulus or exponent too small,
 *   #rba_BCL_ERR_INVALID will be returned and the context is invalid.
 * - If the private key is unsupported, #rba_BCL_ERR_UNSUPPORTED will be returned
 *   and the context is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_Sp1InitPrepare(
		/*@out@*/ rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[],
		const rba_BCL_PkC_Rsa_PrivKey_ut *privKey_pu );


/*!
 * \brief Do initialisation of RSA SP1 operation.
 * 	\param[in,out] ctx_ps	Pointer to context to be initialised.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Operation still ongoing, call again.
 *
 * Actually compute RSA initialisation. Call this function one or more times,
 * until it returns #rba_BCL_RET_OK.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_Sp1InitRun(
		rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps );


/*!
 * \brief Return modulus size, in bits.
 * 	\param[in] ctx_ps	Pointer to already initialised SP1 context.
 * 	\return Modulus size, in bits.
 *
 * When using a non-CRT method of the private RSA key, the number of bits of
 * the modulus set in rba_BCL_PkC_Rsa_Sp1InitPrepare() is returned.
 *
 * When using a CRT method of the private RSA key, the addition of the two
 * bit counts of prime p and prime q, set in rba_BCL_PkC_Rsa_Sp1InitPrepare(), will be
 * returned.
 *
 * Initialisation preparation for the context at \a ctx_ps shall be success
 * prior to this call, i.e. it can be used after a single successful call to
 * rba_BCL_PkC_Rsa_Sp1InitPrepare(). If this pre-condition is not met, the result is
 * undefined.
 */
extern
size_t rba_BCL_PkC_Rsa_Sp1GetModulusLenBits(
		const rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps );


/*!
 * \brief Prepare for RSASP1 run.
 * 	\param[in,out] ctx_ps	Pointer to initialised context.
 * 	\param[in] mpiM_paL		Pointer to encoded message, an allocated GIGA MPI.
 * 	\param[out] mpiS_paL	Pointer to signature, a valid GIGA MPI.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INPUT_LEN	Error: s >= n.
 *
 * Prepare a new RSASP1 run, using the already initialised context at \a ctx_ps.
 * The input is the encoded message (MPI) at \a mpiM_paL, and the output will be
 * at \a mpiS_paL. After the computation, it will hold that m = s^d mod n,
 * wherby n is defined as p * q.
 * Note that this functionc an be also used for the decryption of messages.
 *
 * \a mpiM_paL and \a mpiS_paL may be aliases.
 *
 * This function will only prepare the requested operation. One or more calls to
 * rba_BCL_PkC_Rsa_Sp1DoRun() are needed before the result has been computed.
 *
 * - If successful, #rba_BCL_RET_OK will be returned. Use one or more calls to
 *   rba_BCL_PkC_Rsa_Sp1DoRun() to compute the result.
 * - If the given signature is larger than or equal to the modulus,
 *   #rba_BCL_ERR_INPUT_LEN will be returned and the preparation has failed.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_Sp1DoPrepare(
		rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiM_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiS_paL[] );


/*!
 * \brief Do computation of RSASP1 operation.
 * 	\param[in,out] ctx_ps	Pointer to prepared context.
 * 	\param[in] mpiM_paL		Pointer to encoded message, an allocated GIGA MPI.
 * 	\param[out] mpiS_paL	Pointer to signature, a valid GIGA MPI.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Operation still ongoing, call again.
 *
 * Actually compute RSASP1. Call this function one or more times, until it
 * returns #rba_BCL_RET_OK.
 *
 * \a mpiM_paL and \a mpiS_paL have to be consistency provided in the call to
 * rba_BCL_PkC_Rsa_Sp1DoPrepare() and each following call to this function.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Rsa_Sp1DoRun(
		rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiM_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiS_paL[] );

#define rba_BCL_PkC_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  
		
/************************************************************
 * Inline functions
 */

#endif /* RBA_BCL_PKC_RSA_PRIV_H */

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
