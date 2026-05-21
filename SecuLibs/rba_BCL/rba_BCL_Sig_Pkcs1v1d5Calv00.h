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
 * $Name______:rba_BCL_Sig_Pkcs1v1d5Calv00$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/























































































































/****************************************************************
 * $Id: 9496b71de59ca0a2489b830c43806cd77a72a990 $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief RSASSA-PKCS1-v1_5 based on CAL Hash: public header.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This file includes the public header file of the signature algorithm
 * RSASSA-PKCS1-v1_5, based on CAL Hash, as specified in sect. 8.2 of:
 *	- RSA Labs. PKCS#1 v2.1: RSA Cryptography Standard. June 2002.
 *
 * We currently support RIPEMD-160, SHA1, SHA2-224 and SHA2-256 as underlying
 * hash functions, using the following OIDs:
 * 	- id-rmd160 OBJECT IDENTIFIER ::= {iso(1) identified-organization(3)
 * 	  teletrust(36) algorithm(3) hashAlgorithm(2) 1}
 * 	- id-sha1 OBJECT IDENTIFIER ::= {iso(1) identified-organization(3) oiw(14)
 * 	  secsig(3) algorithms(2) 26}
 * 	- id-sha224 OBJECT IDENTIFIER ::= {joint-iso-itu-t(2) country(16) us(840)
 * 	  organization(1) gov(101) csor(3) nistalgorithm(4) hashalgs(2) 4}
 * 	- id-sha256 OBJECT IDENTIFIER ::= {joint-iso-itu-t(2) country(16) us(840)
 * 	  organization(1) gov(101) csor(3) nistalgorithm(4) hashalgs(2) 1}
 *
 * These OIDs have been standardised in, e.g.:
 *	- RSA Labs. PKCS#1 v2.1: RSA Cryptography Standard. June 2002.
 *	- RSA Labs. PKCS#1 v2.2: RSA Cryptography Standard. October 2012.
 * 	- TeleTrusT. MailTrusT Version 2 -- Algorithmen. March 1999.
 *
 * Currently, the encoded AlgorithmIdentifier in the DigestInfo field
 * needs have a parameters field of type NULL. Note that this is not compliant
 * to PKCS#1 v2.2: in sect. B.1, this standard requires all verifiers to also
 * accept omitted parameter fields.
 * Furthermore, we only accept the DER-encoded value of DigestInfo, i.e., BER
 * encoding as allowed by v1.5 is not supported.
 */
#ifndef RBA_BCL_SIG_Pkcs1v1d5Calv00_H
#define RBA_BCL_SIG_Pkcs1v1d5Calv00_H

#include "rba_BCL_Hash_calhash.h"
#include "rba_BCL_Pkc_Rsa_Pub.h"
#if (rba_BCL_CONFIG_Sig_WITH_CAL == 1)
#  include "rba_BCL_Sig_calsig_core.h"
#endif



/************************************************************
 * Type definitions
 */

/*!
 * \brief Context type for RSASSA-PKCS1-v1_5 signature verification
 *
 * This context type encapsulates the necessary state for a RSASSA-PKCS1-v1_5
 * signature verification.
 */
typedef struct rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_s
{
#if (rba_BCL_CONFIG_Sig_WITH_CAL == 1)
	const rba_BCL_Sig_Cal_Descr_st *descr_ps;
#endif /* (rba_BCL_CONFIG_Sig_WITH_CAL == 1) */

	/* Persistent after state INIT_DONE */
	rba_BCL_PkC_Rsa_Vp1Ctx_st vp1Ctx_s;					/*!< RSA VP1 context */
	rba_BCL_Hash_Cal_Ctx_ut hashCtx_u;					/*!< CAL Hash context */
	rba_BCL_Cal_Id_t hashId;							/*!< CAL Hash identifier */

	/* Persistent after state PREPARE_DONE */
	const uint8 *refHash_pau8;	/*!< Input: Pointer to Hash(message).
								     Length fixed by configured hash function. */
	const uint8 *sig_pau8;		/*!< Input: Pointer to signature.
								     Length fixed by modulus length (pubKey). */

	/* Temporary buffers, non-persistent between calls */
	union {
		/*! Temp. storage for signature as MPI, reused to store EM as MPI */
		rba_BCL_PkC_Mpi_Limb_t sigOrEm_aL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA];
	} tmp0_u;
	union {
		/*! Temp. buffer used in between VP1 calls */
		rba_BCL_PkC_Mpi_Limb_t vp1Tmp_aL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * rba_BCL_PkC_Rsa_VP1_TMP_MPI_SPACES];
		/*! Temp. buffer to hold EM as uint8 array */
		uint8 em_au8[rba_BCL_PkC_Mpi_GIGA_LEN];
	} tmp1_u;

	/* Persistent in any state */
	uint8 state_u8;						/*!< State of signature verification */
} rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st;












/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Maximum signature length in bytes.
 *
 * This define represents the maximum signature length in bytes. Here, this is
 * upper-bounded by the available GIGA MPI.
 */
#define rba_BCL_Sig_Pkcs1v1d5Calv00_MAX_SIGNATURE_LEN		rba_BCL_PkC_Mpi_GIGA_MODULUS_LEN


/************************************************************
 * Public declarations
 */

#define rba_BCL_Sig_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
 
/*!
 * \brief Prepare initialisation of RSASSA-PKCS1-v1_5 signature verification.
 * 	\param[out] ctx_ps		Pointer to context to be initialised.
 * 	\param[in] pubKey_pu	Pointer to RSA public key to use.
 * 	\param[in] hashId		CAL identifier of hash function.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_ERR_INVALID		Error: Public key invalid.
 *  \return #rba_BCL_ERR_UNSUPPORTED	Error: Hash function not found.
 *
 *
 * Initialise the RSASSA-PKCS1-v1_5 context at \a ctx_ps to be used with the RSA
 * public key at \a pubKey_pu.
 *
 * The actual computation will be done in rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyInitRun().
 * Thus, one or more calls to this function will be required after calling
 * the function at hand.
 *
 * 	- If successful, return #rba_BCL_RET_OK. The caller may go ahead calling
 * 	  rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyInitRun().
 * 	- If the public key is invalid, e.g., even modulus or exponent too small,
 * 	  #rba_BCL_ERR_INVALID will be returned and the context is invalid.
 * 	- If the hash function specified by \a hashId is not available, the return
 * 	  code will be #rba_BCL_ERR_UNSUPPORTED and the operation has failed.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyInitPrepare(
		/*@out@*/ rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps,
		const rba_BCL_PkC_Rsa_PubKey_ut *pubKey_pu,
		const rba_BCL_Cal_Id_t hashId );

/*!
 * \brief Compute next chunk of RSASSA-PKCS1-v1_5 signature verification initialisation.
 * 	\param[in,out] ctx_ps	Pointer to init-prepared context.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Operation ongoing, call function again.
 * 	\return #rba_BCL_ERR_STATE	Error: called in invalid state.
 *
 * Actually compute the initialisation of RSASSA-PKCS1-v1_5, for the context at
 * \a ctx_ps.
 *
 * 	- If #rba_BCL_RET_OK is returned, all computations have been completed
 * 	  and the caller may go ahead by verifying actual signatures using
 * 	  rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyPrepare().
 * 	- If #rba_BCL_RET_AGAIN is returned, additional operations have to
 * 	  be performed and one or more calls to rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyInitRun()
 * 	  are required.
 * 	- If #rba_BCL_ERR_STATE is returned, the context is in an invalid state for this
 * 	  function. The context remains valid and the caller may try again.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyInitRun(
		rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps );


/*!
 * \brief Prepare for RSASSA-PKCS1-v1_5 signature verification.
 * 	\param[in,out] ctx_ps		Pointer to initialised RSASSA-PKCS1-v1_5 context.
 * 	\param[in] hashLen_l		Length of hash buffer at \a hash_pau8, in bytes
 * 	\param[in] hash_pau8		Pointer to reference hash value.
 * 	\param[in] sigLen_l			Length of signature buffer at \a sig_pau8, in bytes.
 * 	\param[in] sig_pau8			Pointer to signature value.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INPUT_LEN	Error: signature or hash length invalid.
 * 	\return #rba_BCL_ERR_STATE		Error: called in invalid state.
 *
 * Prepare for a RSASSA-PKCS1-v1_5 verification run using context
 * at \a ctx_ps. It will be verified whether the signature at
 * \a sig_pau8 is valid with respect to the public key and
 * the given reference hash value of the message at \a hash_pau8.
 *
 * The actual computation will be done in rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyRun().
 * Thus, one or more calls to this function will be required before
 * the signature verification result can be fetched via
 * rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyGetResult().
 *
 * 	- Returns #rba_BCL_RET_OK if successful. Caller may go ahead calling
 * 	  rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyRun().
 * 	- Returns #rba_BCL_ERR_INPUT_LEN if:
 * 		-# the hash value length does not match the configured hash function.
 * 		   Note that digest truncation is NOT allowed for digital signatures.
 * 		-# or, if the signature length does not fit to the public key.
 * 	- Returns #rba_BCL_ERR_STATE if the context is in an invalid state
 * 	  for this function.
 *
 * In all error cases, the context remains valid and the caller may
 * try again.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyPrepare(
		rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps,
		const size_t hashLen_l,
		const uint8 hash_pau8[],
		const size_t sigLen_l,
		const uint8 sig_pau8[] );

/*!
 * \brief Compute next chunk of RSASSA-PKCS1-v1_5 signature verification.
 * 	\param[in,out] ctx_ps		Pointer to prepared context.
 * 	\return #rba_BCL_RET_OK				Operation done.
 * 	\return #rba_BCL_RET_AGAIN			Additional computations necessary.
 * 	\return #rba_BCL_ERR_STATE		Error: called in invalid state.
 *
 *
 * Compute the next chunk of the prepared or ongoing signature
 * verification operation for the context at \a ctx_ps.
 *
 * 	- If #rba_BCL_RET_OK is returned, all computations have been completed
 * 	  and the caller may go ahead by fetching the result via
 * 	  rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyGetResult().
 * 	- If #rba_BCL_RET_AGAIN is returned, additional operations have to
 * 	  be performed and one or more calls to rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyRun()
 * 	  are required.
 * 	- If #rba_BCL_ERR_STATE is returned, the context is in an invalid
 * 	  state for this function. The context remains valid and the
 * 	  caller may try again.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyRun(
		rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps );


/*!
 * \brief Get RSASSA-PKCS1-v1_5 verification result.
 * 	\param[in] ctx_ps		Pointer to context.
 * 	\return #TRUE			If verification was successful.
 * 	\return #FALSE			If an error occurred -or- verification was not
 * 							successful.
 *
 * Get the result of the verification operation done in \a ctx_ps.
 * Use this function after the whole operation has been finished,
 * i.e., after the last call to rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyRun() returned
 * #rba_BCL_RET_OK.
 */
extern
boolean rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyGetResult(
		rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps );

#define rba_BCL_Sig_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
		
#if (rba_BCL_CONFIG_Sig_WITH_CAL == 1)

#define rba_BCL_Sig_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief CAL descriptor for Pkcs1v1d5Calv00
 *
 * This is the CAL SIG descriptor for Pkcs1v1d5Calv00.
 * As Pkcs1v1d5Calv00 is based on CAL hash, the source behind this descriptor will
 * be able to support all configured hash functions.
 */
extern const
rba_BCL_Sig_Cal_Descr_st rba_BCL_Sig_Pkcs1v1d5Calv00_calDescr_s;

#define rba_BCL_Sig_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#if (rba_BCL_Sig_Cal_MAX_SIGNATURE_LEN < rba_BCL_Sig_Pkcs1v1d5Calv00_MAX_SIGNATURE_LEN)
#  undef  rba_BCL_Sig_Cal_MAX_SIGNATURE_LEN
#  define rba_BCL_Sig_Cal_MAX_SIGNATURE_LEN rba_BCL_Sig_Pkcs1v1d5Calv00_MAX_SIGNATURE_LEN
#endif

#endif /* (rba_BCL_CONFIG_Sig_WITH_CAL == 1) */


/************************************************************
 * Inline functions
 */


#endif /* RBA_BCL_SIG_Pkcs1v1d5Calv00_H */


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
