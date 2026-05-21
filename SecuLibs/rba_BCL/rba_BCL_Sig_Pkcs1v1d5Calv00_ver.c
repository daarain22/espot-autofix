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
 * $Name______:rba_BCL_Sig_Pkcs1v1d5Calv00_ver$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/



























































































































/****************************************************************
 * $Id: f6a37aaf9caaf2537a7ef0589fca89b49029ed7a $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief RSASSA-PKCS1-v1_5 signature verification based on CAL Hash.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This file includes the source of signature algorithm RSASSA-PKCS1-v1_5,
 * based on CAL Hash, as specified in sect. 8.2 of:
 *	- RSA Labs. PKCS#1 v2.1: RSA Cryptography Standard. June 2002.
 * This source file contains parts needed for signature verification only.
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
 * 	  organization(1) gov(101) csor(3) nistalgorithm(4) hashalgs(2) 1}.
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
 *
 * This variant is sliced. Actual execution timing depends on the slicing
 * properties of the underlying modules.
 */
#include "rba_BCL_Sig_Pkcs1v1d5Calv00.h"
#include "rba_BCL_Core_au8lib.h"


/************************************************************
 * Private type definitions
 */


/************************************************************
 * C preprocessor definitions
 */

#define STATE_INVALID_u8			((uint8)0xF0)
#define STATE_INIT_PREPARE_DONE_u8	((uint8)0xE1)
#define STATE_INIT_DONE_u8			((uint8)0xD2)
#define STATE_PREPARE_DONE_u8		((uint8)0xC3)
#define STATE_VP1_PREPARE_DONE_u8	((uint8)0xB4)
#define STATE_VP1_DONE_u8			((uint8)0xA4)
#define STATE_TOOS_DONE_u8			((uint8)0x96)
#define STATE_DONE_SUCC_u8			((uint8)0x87)
#define STATE_DONE_FAIL_u8			((uint8)0x78)


/************************************************************
 * Private declarations
 */

#define rba_BCL_Sig_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  
 
/*!
 * \brief Check EMSA-PKCS1-v1_5 encoding
 * 	\param[in,out] ctx_ps	Pointer to RSASSA-PKCS1-v1_5 context.
 * 	\param[in] hashLen_l	Length of hash value at \a hash_pau8, in bytes
 * 	\param[in] hash_pau8	Pointer to buffer containing reference hash value
 * 	\param[in] emLen_l		Length of EM at \a em_pau8, in bytes
 * 	\param[in] em_pau8		Pointer to EM buffer.
 * 	\return #TRUE			Encoding is valid.
 * 	\return #FALSE			Encoding is invalid.
 *
 * Check EMSA-PKCS1-v1_5 encoding in EM at \a em_pau8, against reference
 * hash value at \a hash_pau8, based on the encoding steps in sect. 9.2.
 *
 * Important: this function guarantees that no partial information
 * 	about the checks is output. Obviously, this is not strictly
 * 	required as an attacker may carry out the checks himself.
 *
 * We assume that the value of #TRUE is:
 * 	-# Unsigned integer, in particular different from zero.
 * 	-# Sufficiently small so that adding it up (emLen_l + 1) times can be stored
 * 	   in an #uint32.
 *
 * This function includes rudimentary protection against simple fault attacks
 * by using a "magic value" to determine whether all checks have been completed
 * successfully. This may be subject to aggressive compiler optimisation and
 * therefore its effectiveness needs to be checked experimentally using the
 * resulting binary.
 *
 * Important: the result is currently transferred as a simple #boolean and may be
 * subject to a fault attack, based on the effective values of #TRUE and
 * #FALSE.
 */
static
boolean EmsaPkcs1v1d5Verify(
		const rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps,
		const size_t hashLen_l,
		const uint8 hash_pau8[],
		const size_t emLen_l,
		const uint8 em_pau8[] );

#define rba_BCL_Sig_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 		

/************************************************************
 * Private implementation
 */
 
#define rba_BCL_Sig_START_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"  

#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1)
/*!
 * \brief DigestInfo prefix for RIPEMD-160
 *
 * This is the prefix for DER-encoded DigestInfo (except the hash value itself)
 * for RIPEMD-160, as standardised in sect. 4.1.4 of MailTrusT Version 2.
 *
 * It contains a NULL parameters field in the AlgorithmIdentifier.
 */
static const
uint8 _diPrefix_Ripemd160_au8[] = {
		0x30U, 0x21U, 0x30U, 0x09U, 0x06U, 0x05U, 0x2BU, 0x24U,
		0x03U, 0x02U, 0x01U, 0x05U, 0x00U, 0x04U, 0x14U
};
#endif /* (rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1) */

#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1)
/*!
 * \brief DigestInfo prefix for SHA-1
 *
 * This is the prefix for DER-encoded DigestInfo (except the hash value itself)
 * for SHA-1, as given in sect. 9.2 note 1 and sect. A.2.4.
 *
 * It contains a NULL parameters field in the AlgorithmIdentifier.
 */
static const
uint8 _diPrefix_ShaOne160_au8[] = {
		0x30U, 0x21U, 0x30U, 0x09U, 0x06U, 0x05U, 0x2bU, 0x0eU,
		0x03U, 0x02U, 0x1aU, 0x05U, 0x00U, 0x04U, 0x14U
};
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1) */


#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1)
/*!
 * \brief DigestInfo prefix for SHA2-224
 *
 * This is the prefix for DER-encoded DigestInfo (except the hash value itself)
 * for SHA2-224, as given in sect. 9.2 note 1 and sect. A.2.4 of PKCS#1 v2.2
 * and in the separate note on RSA Labs' homepage for v2.1.
 *
 * It contains a NULL parameters field in the AlgorithmIdentifier.
 */
static const
uint8 _diPrefix_ShaTwo224_au8[] = {
		0x30U, 0x2dU, 0x30U, 0x0dU, 0x06U, 0x09U, 0x60U, 0x86U,
		0x48U, 0x01U, 0x65U, 0x03U, 0x04U, 0x02U, 0x04U, 0x05U,
		0x00U, 0x04U, 0x1cU
};
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1) */


#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1)
/*!
 * \brief DigestInfo prefix for SHA2-256
 *
 * This is the prefix for DER-encoded DigestInfo (except the hash value itself)
 * for SHA2-256, as given in sect. 9.2 note 1 and sect. A.2.4.
 *
 * It contains a NULL parameters field in the AlgorithmIdentifier.
 */
static const
uint8 _diPrefix_ShaTwo256_au8[] = {
		0x30U, 0x31U, 0x30U, 0x0dU, 0x06U, 0x09U, 0x60U, 0x86U,
		0x48U, 0x01U, 0x65U, 0x03U, 0x04U, 0x02U, 0x01U, 0x05U,
		0x00U, 0x04U, 0x20U
};
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1) */

#define rba_BCL_Sig_STOP_SEC_CONST_8
#include "rba_BCL_Core_MemMap.h"  

#define rba_BCL_Sig_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  

static
boolean EmsaPkcs1v1d5Verify(
		const rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps,
		const size_t hashLen_l,
		const uint8 hash_pau8[],
		const size_t emLen_l,
		const uint8 em_pau8[] )
{
	size_t diPrefixLen_l, tLen_l, offset_l, i;
	const uint8 *diPrefix_pau8;
	uint32 valid_u32 = 0U;		/* magic value used for error checks */


	/* Step (1)
	 * 		Our interface accepts Hash(message) instead of the message itself.
	 * 		This is allowed as per note 3 on page 34.
	 * 		Check the hash value length here, though */
	valid_u32 += (uint32)(
					hashLen_l == rba_BCL_Hash_Cal_GetDigestLen( &ctx_ps->hashCtx_u ));

	/* Step (2): determine DigestInfo length and reference value */
	switch(ctx_ps->hashId)
	{
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1)
	case rba_BCL_Cal_ID_HASH_Ripemd160:
	{
		diPrefix_pau8 = &_diPrefix_Ripemd160_au8[0];
		diPrefixLen_l = sizeof(_diPrefix_Ripemd160_au8);
		break;
	}
#endif /* (rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1) */
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1)
	case rba_BCL_Cal_ID_HASH_ShaOne160:
	{
		diPrefix_pau8 = &_diPrefix_ShaOne160_au8[0];
		diPrefixLen_l = sizeof(_diPrefix_ShaOne160_au8);
		break;
	}
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1) */
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1)
	case rba_BCL_Cal_ID_HASH_ShaTwo224:
	{
		diPrefix_pau8 = &_diPrefix_ShaTwo224_au8[0];
		diPrefixLen_l = sizeof(_diPrefix_ShaTwo224_au8);
		break;
	}
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1) */
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1)
	case rba_BCL_Cal_ID_HASH_ShaTwo256:
	{
		diPrefix_pau8 = &_diPrefix_ShaTwo256_au8[0];
		diPrefixLen_l = sizeof(_diPrefix_ShaTwo256_au8);
		break;
	}
#endif /* (rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1) */
	default:
	{
		valid_u32 = 0U;
		diPrefixLen_l = 0U;
		diPrefix_pau8 = NULL_PTR;
		break;
	}
	}
	tLen_l = (diPrefixLen_l + hashLen_l);


	/* Step (3): check emLen >= 11 + tLen */
	valid_u32 += (uint32)(emLen_l >= (11U + tLen_l));

	/* Step (4): check left-most two octets */
	valid_u32 += (uint32)((em_pau8[0] == 0x00U) && (em_pau8[1] == 0x01U));
	
	/* Step (5): check PS */
	for( offset_l = 2U; offset_l < (emLen_l - tLen_l - 1U); offset_l++)
	{
		valid_u32 += (uint32)(em_pau8[offset_l] == 0xFFU);
	}

	/* Step (6): check octet after PS */
	valid_u32 += (uint32)(em_pau8[offset_l] == 0x00U);
	offset_l++;
	
	/* Step (7): check DigestInfo prefix */
	for( i = 0U; i < diPrefixLen_l; i++)
	{
		valid_u32 += (uint32)(em_pau8[offset_l + i] == diPrefix_pau8[i]);
	}
	offset_l += diPrefixLen_l;

	/* Step (8): check encoded hash value against reference */
	for( i = 0U; i < hashLen_l; i++)
	{
		valid_u32 += (uint32)(em_pau8[offset_l + i] == hash_pau8[i]);
	}


	/* now compare valid_u32 with the number of expected additions of #TRUE */
	return (boolean)(valid_u32 == ((uint32)TRUE * (1U + (uint32)emLen_l)));
}

#define rba_BCL_Sig_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  


















/************************************************************
 * Public implementation
 */

#define rba_BCL_Sig_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   
 
rba_BCL_Ret_t rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyInitPrepare(
		/*@out@*/ rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps,
		const rba_BCL_PkC_Rsa_PubKey_ut *pubKey_pu,
		const rba_BCL_Cal_Id_t hashId )
{
	rba_BCL_Ret_t ret;


	ctx_ps->state_u8 = STATE_INVALID_u8;

	ctx_ps->hashId = hashId;


	ret = rba_BCL_Hash_Cal_Factory( &ctx_ps->hashCtx_u, hashId );
	if( rba_BCL_RET_OK == ret )
	{
		ret = rba_BCL_PkC_Rsa_Vp1InitPrepare(
			&ctx_ps->vp1Ctx_s,
			&ctx_ps->tmp1_u.vp1Tmp_aL[0],
			pubKey_pu );
	}
	if( rba_BCL_RET_OK == ret )
	{
		ctx_ps->state_u8 = STATE_INIT_PREPARE_DONE_u8;	/* next */
	}


	return ret;
}


rba_BCL_Ret_t rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyInitRun(
		rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps )
{
	rba_BCL_Ret_t ret;


	switch(ctx_ps->state_u8)
	{
	case STATE_INIT_PREPARE_DONE_u8:
	{
		ret = rba_BCL_PkC_Rsa_Vp1InitRun( &ctx_ps->vp1Ctx_s);
		if( rba_BCL_RET_OK == ret)
		{
			ctx_ps->state_u8 = STATE_INIT_DONE_u8;	/* next */
		}

		break;
	}
	default:
	{
		ret = rba_BCL_ERR_STATE;
		break;
	}
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyPrepare(
		rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps,
		const size_t hashLen_l,
		const uint8 hash_pau8[],
		const size_t sigLen_l,
		const uint8 sig_pau8[] )
{
	size_t modLenBits_l;
	rba_BCL_Ret_t ret;


	switch( ctx_ps->state_u8 )
	{
	case STATE_INIT_DONE_u8:
	case STATE_PREPARE_DONE_u8:	/* also allow to start over */
	case STATE_VP1_PREPARE_DONE_u8:
	case STATE_VP1_DONE_u8:
	case STATE_TOOS_DONE_u8:
	case STATE_DONE_SUCC_u8:
	case STATE_DONE_FAIL_u8:
	{
		ret = rba_BCL_ERR_INPUT_LEN;

		modLenBits_l = rba_BCL_PkC_Rsa_Vp1GetModulusLenBits( &ctx_ps->vp1Ctx_s );

		/* Make sure hashLen matches configured one, and */
		/* Step (1): check sigLen */
		if( (hashLen_l == rba_BCL_Hash_Cal_GetDigestLen( &ctx_ps->hashCtx_u ))
			&& (sigLen_l == rba_BCL_Core_DIVRI_U(modLenBits_l, 8)))
		{
			ctx_ps->refHash_pau8 = hash_pau8;
			ctx_ps->sig_pau8 = sig_pau8;
			ctx_ps->state_u8 = STATE_PREPARE_DONE_u8;	/* next */
			ret = rba_BCL_RET_OK;
		}

		break;
	}
	default:
	{
		ret = rba_BCL_ERR_STATE;
		break;
	}
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyRun(
		rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps )
{
	size_t modLenBits_l, sigLen_l, emLen_l, hashLen_l;

	rba_BCL_Ret_t ret;
	/* shortcuts */
	uint8 *em_pau8 = &ctx_ps->tmp1_u.em_au8[0];
	rba_BCL_PkC_Mpi_Limb_t *sigOrEm_paL = &ctx_ps->tmp0_u.sigOrEm_aL[0];


	/*
	 * Steps: cf. RSASSA-*-VERIFY
	 */
	modLenBits_l = rba_BCL_PkC_Rsa_Vp1GetModulusLenBits( &ctx_ps->vp1Ctx_s );
	sigLen_l = rba_BCL_Core_DIVRI_U(modLenBits_l, 8U);	/* by Step (1) */

	emLen_l = sigLen_l;


	switch( ctx_ps->state_u8 )
	{
	case STATE_PREPARE_DONE_u8:
	{
		ctx_ps->state_u8 = STATE_DONE_FAIL_u8;

		/* Step (1): already done in VerifyPrepare */
		/* Step (2a): OS2IP.
		 * 	Impossible to fail due to the checks done before, and wrt. the
		 * 	modulus size, but be verbose here.
		 */
		ret = rba_BCL_PkC_Mpi_FromOS(
				rba_BCL_PkC_Mpi_LIMBS_PER_GIGA,
				sigLen_l,
				ctx_ps->sig_pau8,
				sigOrEm_paL );
		if( rba_BCL_RET_OK == ret)
		{
			/* Step (2b): run RSAVP1 */
			ret = rba_BCL_PkC_Rsa_Vp1DoPrepare(
					&ctx_ps->vp1Ctx_s,
					sigOrEm_paL,
					sigOrEm_paL );
		}
		if( rba_BCL_RET_OK == ret)
		{
			ctx_ps->state_u8 = STATE_VP1_PREPARE_DONE_u8;	/* next */
			ret = rba_BCL_RET_AGAIN;
		}

		/* Consider "OS2IP failure" a verification failure */
		/* Consider "signature representative out of range" a verification failure. */
		if( rba_BCL_ERR_INPUT_LEN == ret)
		{
			/* state already DONE_FAIL */
			ret = rba_BCL_RET_OK;
		}

		break;
	}
	case STATE_VP1_PREPARE_DONE_u8:
	{
		ret = rba_BCL_PkC_Rsa_Vp1DoRun(
					&ctx_ps->vp1Ctx_s,
					sigOrEm_paL,
					sigOrEm_paL );
		if (rba_BCL_RET_OK == ret)
		{
			ctx_ps->state_u8 = STATE_VP1_DONE_u8;	/* next */
			ret = rba_BCL_RET_AGAIN;
		}

		break;
	}
	case STATE_VP1_DONE_u8:
	{
		ctx_ps->state_u8 = STATE_DONE_FAIL_u8;

		/* Step (2c): run I2OSP, and handle error if number too large		*/
 		ret = rba_BCL_PkC_Mpi_ToOS(
				rba_BCL_PkC_Mpi_LIMBS_PER_GIGA,
				sigOrEm_paL,
				emLen_l,
				em_pau8 );
		if( rba_BCL_RET_OK == ret)
		{
			ctx_ps->state_u8 = STATE_TOOS_DONE_u8;		/* next */
			ret = rba_BCL_RET_AGAIN;
		}
		/* Consider "integer too large" a verification failure. */
		if( rba_BCL_ERR_BUFSIZE == ret)
		{
			/* state already DONE_FAIL */
			ret = rba_BCL_RET_OK;
		}

		break;
	}
	case STATE_TOOS_DONE_u8:
	{
		ctx_ps->state_u8 = STATE_DONE_FAIL_u8;
		ret = rba_BCL_RET_OK;

		/* Step (3): EMSA-*-VERIFY									*/
		hashLen_l = rba_BCL_Hash_Cal_GetDigestLen( &ctx_ps->hashCtx_u );
		if( EmsaPkcs1v1d5Verify(
				ctx_ps,
				hashLen_l, ctx_ps->refHash_pau8,

				emLen_l, em_pau8

			))
		{
			ctx_ps->state_u8 = STATE_DONE_SUCC_u8;
		}

		break;
	}
	default:
	{
		ret = rba_BCL_ERR_STATE;
		break;
	}
	}

	return ret;
}


boolean rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyGetResult(
		/* MISRA RULE 16.7 VIOLATION: no const qualifier to allow state in further versions */
		rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st *ctx_ps )
{
	return (ctx_ps->state_u8 == STATE_DONE_SUCC_u8);
}

#define rba_BCL_Sig_STOP_SEC_CODE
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
 * $
 **********************************************************************************************************************
</BASDKey>
*/