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
 * $Name______:rba_BCL_Pkc_Rsa_Pub$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: Rsa_Pub.c 151 2014-10-28 15:27:32Z fgrehl $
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
 * 	- RSA Labs. PKCS#1 v2.1: RSA Cryptography Standard. June 2002.
 *
 * Currently supported are:
 * 	- PKCS#1 RSAVP1 primitive, cf. sect. 5.2.2.
 * 	- Public keys held in #rba_BCL_PkC_Rsa_PubKey_st.
 * 	- Raw RSA public keys, cf. rba_BCL_PkC_Rsa_PubKeyFromRawKey().
 */
#include "rba_BCL_Pkc_Rsa_Pub.h"
#include "rba_BCL_Core_au8lib.h"


/************************************************************
 * Private type definitions
 */


/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Private declarations
 */

#define STATE_INVALID		0xF0
#define STATE_INIT_PREPARE	0xE1
#define STATE_INIT			0xD2
#define STATE_POW			0xC3


/************************************************************
 * Private implementation
 */


/************************************************************
 * Public implementation
 */
 
#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"     

rba_BCL_Ret_t rba_BCL_PkC_Rsa_PubKeyFromRawKey(
		const size_t rawKeyLen_l,
		const uint8 rawKey_pau8[],
		/*@out*/ rba_BCL_PkC_Rsa_PubKey_ut *pubKey_pu )
{
	size_t modulusLen_l, pubExpLen_l;
	rba_BCL_Ret_t ret = rba_BCL_ERR_INVALID;


	if( rawKeyLen_l > 5)
	{
		modulusLen_l = ((size_t)(rawKey_pau8[1]) << 8) + rawKey_pau8[2];
		pubExpLen_l = ((size_t)(rawKey_pau8[3]) << 8) + rawKey_pau8[4];
		if	(	   (rawKey_pau8[0] == rba_BCL_PkC_Cal_KEYTYPE_RSA_PUB)
				&& (modulusLen_l  > 0)
				&& (pubExpLen_l > 0)
				&& (rawKeyLen_l == (5+modulusLen_l+pubExpLen_l))
			)
		{
			ret = rba_BCL_PkC_Rsa_PubKeyFromOS(
					modulusLen_l, &rawKey_pau8[5],
					pubExpLen_l,  &rawKey_pau8[5+modulusLen_l],
					pubKey_pu );
		}
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_PkC_Rsa_PubKeyFromOS(
		const size_t modulusLen_l,
		const uint8 modulus_pau8[],
		const size_t pubExpLen_l,
		const uint8 pubExp_pau8[],
		/*@out*/ rba_BCL_PkC_Rsa_PubKey_ut *pubKey_pu )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_BUFSIZE;
	/* shortcuts */
	rba_BCL_PkC_Rsa_PubKey_st *pubKey_ps = &pubKey_pu->pubKey_s;

	/*
	 * Currently no limit for the public exponent, as the caller needs to
	 * provide the storage and we do not encode it.
	 */
	if( modulusLen_l <= rba_BCL_PkC_Mpi_GIGA_MODULUS_LEN)
	{
		pubKey_pu->keyType_e = rba_BCL_PkC_Cal_KEYTYPE_RSA_PUB;
		pubKey_ps->modulusLen_l = modulusLen_l;
		pubKey_ps->modulus_pau8 = modulus_pau8;
		pubKey_ps->pubExpLen_l = pubExpLen_l;
		pubKey_ps->pubExp_pau8 = pubExp_pau8;

		ret = rba_BCL_RET_OK;
	}

	return ret;
}



rba_BCL_Ret_t rba_BCL_PkC_Rsa_Vp1InitPrepare(
		/*@partial@*/ rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[],
		const rba_BCL_PkC_Rsa_PubKey_ut *pubKey_pu )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_INVALID;
	/* shortcuts */
	const uint8 *pubExp_pau8;
	size_t pubExpLen_l;
	const rba_BCL_PkC_Rsa_PubKey_st *pubKey_ps;


	ctx_ps->state_u8 = STATE_INVALID;
	ctx_ps->pubKey_ps = NULL_PTR;
	ctx_ps->mpiTmpBuf_paL = mpiTmpBuf_paL;
	switch( pubKey_pu->keyType_e )
	{
	case rba_BCL_PkC_Cal_KEYTYPE_RSA_PUB:
	{
		pubKey_ps = &pubKey_pu->pubKey_s;
		ctx_ps->pubKey_ps = pubKey_ps;
		pubExp_pau8 = pubKey_ps->pubExp_pau8;
		pubExpLen_l = pubKey_ps->pubExpLen_l;

		/* Check: e >= 3, cf. sect. 3.1 */
		if( 0 <= rba_BCL_Core_Au8Lib_CmpI(pubExpLen_l, pubExp_pau8, 3U ))
		{
			/* check modulus size wrt. MPI, and convert */
			ret = rba_BCL_PkC_GigaEXP_PubInitPrepare(
				&ctx_ps->gigaExpCtx_s,
				mpiTmpBuf_paL,
				pubKey_ps->modulusLen_l,
				pubKey_ps->modulus_pau8 );
		}
		break;
	}
	default:
	{
		/* nothing to be done- already invalid */
		break;
	}
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_PkC_Rsa_Vp1InitRun(
		/*@partial@*/ rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps )
{
	return rba_BCL_PkC_GigaEXP_PubInitRun(
			&ctx_ps->gigaExpCtx_s,
			ctx_ps->mpiTmpBuf_paL,
			ctx_ps->pubKey_ps->modulusLen_l,
			ctx_ps->pubKey_ps->modulus_pau8 );
}


size_t rba_BCL_PkC_Rsa_Vp1GetModulusLenBits(
		const rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps )
{
	return rba_BCL_Core_Au8Lib_GetLenBits(
			ctx_ps->pubKey_ps->modulusLen_l,
			ctx_ps->pubKey_ps->modulus_pau8 );
}


rba_BCL_Ret_t rba_BCL_PkC_Rsa_Vp1DoPrepare(
		rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiS_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiM_paL[] )
{
	/* Step (1): Check 0 <= s <= n-1 [in rba_BCL_PkC_GigaEXP_PubPowPrepare()] */
	/* Step (2): m = s^e mod n [prepare next] */
	return rba_BCL_PkC_GigaEXP_PubPowPrepare(
			&ctx_ps->gigaExpCtx_s,
			ctx_ps->pubKey_ps->pubExpLen_l,
			ctx_ps->pubKey_ps->pubExp_pau8,
			mpiS_paL,
			mpiM_paL );
}


rba_BCL_Ret_t rba_BCL_PkC_Rsa_Vp1DoRun(
		rba_BCL_PkC_Rsa_Vp1Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiS_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiM_paL[] )
{
	/* Step (2): m = s^e mod n [running] */
	return rba_BCL_PkC_GigaEXP_PubPowRun(
				&ctx_ps->gigaExpCtx_s,
				ctx_ps->pubKey_ps->pubExpLen_l,
				ctx_ps->pubKey_ps->pubExp_pau8,
				mpiS_paL,
				mpiM_paL );
}

#define rba_BCL_PkC_STOP_SEC_CODE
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