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
 * $Name______:rba_BCL_Pkc_Rsa_Priv$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: Rsa_Priv.c 151 2014-10-28 15:27:32Z fgrehl $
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
 * 	- RSA Labs. PKCS#1 v2.1: RSA Cryptography Standard.
 * 	  June 2002.
 *
 * Currently supported are:
 * 	- PKCS#1 RSASP1 primitive, cf. sect. 5.2.1
 * 	- PKCS#1 RSADP primitive, cf. sect. 5.1.2
 * 	- Private keys held in #rba_BCL_PkC_Rsa_PrivKey_st and rba_BCL_PkC_Rsa_CrtPrivKey_st
 *	  respectively.
 * 	- Raw RSA private keys, cf. rba_BCL_PkC_Rsa_PrivKeyFromRawKey().
 *
 * Note: Currently, there is no difference between RSASP1
 * 	and RSADP.
 */
#include "rba_BCL_Pkc_Rsa_Priv.h"
#include "rba_BCL_Core_au8lib.h"
#include "rba_BCL_Pkc_calpkc_Priv.h"

/************************************************************
 * Private type definitions
 */


/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Private declarations
 */

/************************************************************
 * Private implementation
 */


/************************************************************
 * Public implementation
 */

#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"     

/* non-CRT raw key format is:
 * type (8 bit),
 * modlen (16 bit), explen (16 bit),
 * mod (modlen), exp (explen)
 *
 * CRT raw key format is:
 * type (8 bit), 
 * primePlen (16 bit), primeQlen (16 bit), expPlen (16 bit), expQlen (16 bit), qInvlen (16 bit),
 * primeP (primePlen), primeQ (primeQlen), expP (expPlen), expQ (expQlen), qInv (qInvlen)
 */
rba_BCL_Ret_t rba_BCL_PkC_Rsa_PrivKeyFromRawKey(
		const size_t rawKeyLen_l,
		const uint8 rawKey_pau8[],
		rba_BCL_PkC_Rsa_PrivKey_ut *privKey_pu )
{
	/* non-CRT lengths */
	size_t modulusLen_l, exponentLen_l;
	/* CRT lengths */
	size_t primePLen_l, primeQLen_l, exponentPLen_l, exponentQLen_l, qInvLen_l;

	rba_BCL_Ret_t ret = rba_BCL_ERR_INVALID;

	if( rawKeyLen_l > 5)
	{
		switch( rawKey_pau8[0] )
		{
		case rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV:
		{
			modulusLen_l = ((size_t)(rawKey_pau8[1]) << 8) + rawKey_pau8[2];
			exponentLen_l = ((size_t)(rawKey_pau8[3]) << 8) + rawKey_pau8[4];

			if((modulusLen_l > 0) && (exponentLen_l > 0)
				&& (rawKeyLen_l == (5 + (modulusLen_l + exponentLen_l))))
			{
				ret = rba_BCL_PkC_Rsa_PrivKeyFromOS(
						modulusLen_l, &rawKey_pau8[5],
						exponentLen_l, &rawKey_pau8[modulusLen_l + 5],
						privKey_pu );
			}

			break;
		}
		case rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV:
		{
			if( rawKeyLen_l > 11)
			{
				primePLen_l = ((size_t)(rawKey_pau8[1]) << 8) + rawKey_pau8[2];
				primeQLen_l = ((size_t)(rawKey_pau8[3]) << 8) + rawKey_pau8[4];
				exponentPLen_l = ((size_t)(rawKey_pau8[5]) << 8) + rawKey_pau8[6];
				exponentQLen_l = ((size_t)(rawKey_pau8[7]) << 8) + rawKey_pau8[8];
				qInvLen_l = ((size_t)(rawKey_pau8[9]) << 8) + rawKey_pau8[10];

				if((primePLen_l > 0) && (primeQLen_l > 0)
					&& (exponentPLen_l > 0) && (exponentQLen_l > 0) && (qInvLen_l > 0)
					&& (rawKeyLen_l == (11 + (primePLen_l + primeQLen_l + exponentPLen_l + exponentQLen_l + qInvLen_l))))
				{
					ret = rba_BCL_PkC_Rsa_CrtPrivKeyFromOS(
							primePLen_l, &rawKey_pau8[11],
							primeQLen_l, &rawKey_pau8[11 + primePLen_l],
							exponentPLen_l, &rawKey_pau8[11 + primePLen_l + primeQLen_l],
							exponentQLen_l, &rawKey_pau8[11 + primePLen_l + primeQLen_l + exponentPLen_l],
							qInvLen_l, &rawKey_pau8[11 + primePLen_l + primeQLen_l + exponentPLen_l + exponentQLen_l],
							privKey_pu );
				}
			}

			break;
		}
		default:
		{
			/* nothing to be done. already invalid */
			break;
		}
		}
	}

	return ret;
}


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
		rba_BCL_PkC_Rsa_PrivKey_ut *privKey_pu )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_BUFSIZE;
	/* shortcuts */
	rba_BCL_PkC_Rsa_CrtPrivKey_st *privKey_ps = &privKey_pu->crtPrivKey_s;

	/*
	 * Currently no limit for the private exponent, as the caller needs to
	 * provide the storage and we do not encode it.
	 */
	if( ( primePLen_l <= rba_BCL_PkC_Mpi_HALFGIGA_MODULUS_LEN )
		&& ( primeQLen_l <= rba_BCL_PkC_Mpi_HALFGIGA_MODULUS_LEN )
		&& ( qInvLen_l <= rba_BCL_PkC_Mpi_HALFGIGA_MODULUS_LEN ) )
	{
		privKey_pu->keyType_e = rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV;
		privKey_ps->primePLen_l = primePLen_l;
		privKey_ps->primeP_pau8 = primeP_pau8;
		privKey_ps->primeQLen_l = primeQLen_l;
		privKey_ps->primeQ_pau8 = primeQ_pau8;
		privKey_ps->privExpPLen_l = privExpPLen_l;
		privKey_ps->privExpP_pau8 = privExpP_pau8;
		privKey_ps->privExpQLen_l = privExpQLen_l;
		privKey_ps->privExpQ_pau8 = privExpQ_pau8;
		privKey_ps->qInvLen_l = qInvLen_l;
		privKey_ps->qInv_pau8 = qInv_pau8;

		ret = rba_BCL_RET_OK;
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_PkC_Rsa_PrivKeyFromOS(
		const size_t modulusLen_l,
		const uint8 modulus_pau8[],
		const size_t privExpLen_l,
		const uint8 privExp_pau8[],
		rba_BCL_PkC_Rsa_PrivKey_ut *privKey_pu )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_BUFSIZE;
	/* shortcuts */
	rba_BCL_PkC_Rsa_PrivKey_st *privKey_ps = &privKey_pu->privKey_s;

	/*
	 * Currently no limit for the private exponent, as the caller needs to
	 * provide the storage and we do not encode it.
	 */
	if( modulusLen_l <= rba_BCL_PkC_Mpi_GIGA_MODULUS_LEN)
	{
		privKey_pu->keyType_e = rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV;
		privKey_ps->modulusLen_l = modulusLen_l;
		privKey_ps->modulus_pau8 = modulus_pau8;
		privKey_ps->privExpLen_l = privExpLen_l;
		privKey_ps->privExp_pau8 = privExp_pau8;

		ret = rba_BCL_RET_OK;
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_PkC_Rsa_Sp1InitPrepare(
		/*@partial@*/ rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[],
		const rba_BCL_PkC_Rsa_PrivKey_ut *privKey_pu )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_INVALID;

#if (rba_BCL_CONFIG_PkC_USE_GigaCrtEXP)
	const rba_BCL_PkC_Rsa_CrtPrivKey_st *privKey_ps;
	privKey_ps = &privKey_pu->crtPrivKey_s;
	ctx_ps->privKey_pu = privKey_pu;

	ctx_ps->mpiTmpBuf_paL = mpiTmpBuf_paL;

	/* Some basic length checks, but not a complete key validation. */
	if(    ( privKey_pu->keyType_e == rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV )
		&& ( privKey_ps->privExpPLen_l <= privKey_ps->primePLen_l )
		&& ( privKey_ps->privExpQLen_l <= privKey_ps->primeQLen_l ) )
	{
		/* convert qInv to MPI and store it in the RSA context */
		ret = rba_BCL_PkC_Mpi_FromOS(
			rba_BCL_PkC_Mpi_LIMBS_PER_HALFGIGA,
			privKey_ps->qInvLen_l, &privKey_ps->qInv_pau8[0],
			&ctx_ps->qInv_aL[0] );
		if( rba_BCL_RET_OK == ret )
		{
			/* check modulus size wrt. MPI, and convert */
			ret = rba_BCL_PkC_GigaEXP_CrtPrivInitPrepare(
				&ctx_ps->gigaExpCtx_s,
				mpiTmpBuf_paL,
				privKey_ps->primePLen_l,
				privKey_ps->primeP_pau8,
				privKey_ps->primeQLen_l,
				privKey_ps->primeQ_pau8 );
		}
	}
#else
	const rba_BCL_PkC_Rsa_PrivKey_st *privKey_ps;
	privKey_ps = &privKey_pu->privKey_s;
	ctx_ps->privKey_pu = privKey_pu;

	ctx_ps->mpiTmpBuf_paL = mpiTmpBuf_paL;

	/* Some basic length checks, but not a complete key validation. */
	if(    ( privKey_pu->keyType_e == rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV )
		&& ( privKey_ps->privExpLen_l <= privKey_ps->modulusLen_l ) )
	{
		/* check modulus size wrt. MPI, and convert */
		ret = rba_BCL_PkC_GigaEXP_PrivInitPrepare(
			&ctx_ps->gigaExpCtx_s,
			mpiTmpBuf_paL,
			privKey_ps->modulusLen_l,
			privKey_ps->modulus_pau8 );
	}

#endif

	return ret;
}


rba_BCL_Ret_t rba_BCL_PkC_Rsa_Sp1InitRun(
		/*@partial@*/ rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps )
{
#if (rba_BCL_CONFIG_PkC_USE_GigaCrtEXP)
	return rba_BCL_PkC_GigaEXP_CrtPrivInitRun(
			&ctx_ps->gigaExpCtx_s,
			ctx_ps->mpiTmpBuf_paL,
			ctx_ps->privKey_pu->crtPrivKey_s.primePLen_l,
			ctx_ps->privKey_pu->crtPrivKey_s.primeP_pau8,
			ctx_ps->privKey_pu->crtPrivKey_s.primeQLen_l,
			ctx_ps->privKey_pu->crtPrivKey_s.primeQ_pau8 );
#else
	return rba_BCL_PkC_GigaEXP_PrivInitRun(
			&ctx_ps->gigaExpCtx_s,
			ctx_ps->mpiTmpBuf_paL,
			ctx_ps->privKey_pu->privKey_s.modulusLen_l,
			ctx_ps->privKey_pu->privKey_s.modulus_pau8 );
#endif
}


size_t rba_BCL_PkC_Rsa_Sp1GetModulusLenBits(
		const rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps )
{
#if (rba_BCL_CONFIG_PkC_USE_GigaCrtEXP)
	size_t pLen_l, qLen_l;
	pLen_l = rba_BCL_Core_Au8Lib_GetLenBits(
				ctx_ps->privKey_pu->crtPrivKey_s.primePLen_l,
				ctx_ps->privKey_pu->crtPrivKey_s.primeP_pau8 );

	qLen_l = rba_BCL_Core_Au8Lib_GetLenBits(
				ctx_ps->privKey_pu->crtPrivKey_s.primeQLen_l,
				ctx_ps->privKey_pu->crtPrivKey_s.primeQ_pau8 );

	return pLen_l + qLen_l;
#else
	return rba_BCL_Core_Au8Lib_GetLenBits(
			ctx_ps->privKey_pu->privKey_s.modulusLen_l,
			ctx_ps->privKey_pu->privKey_s.modulus_pau8 );
#endif
}


rba_BCL_Ret_t rba_BCL_PkC_Rsa_Sp1DoPrepare(
		rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiM_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiS_paL[] )
{
#if (rba_BCL_CONFIG_PkC_USE_GigaCrtEXP)
	/* Step (1): Check 0 <= m <= n-1 [in rba_BCL_PkC_GigaEXP_CrtPrivPowPrepare()] */
	/* Step (2): s = m^d mod n [prepare next] */
	return rba_BCL_PkC_GigaEXP_CrtPrivPowPrepare(
			&ctx_ps->gigaExpCtx_s,
			ctx_ps->privKey_pu->crtPrivKey_s.privExpPLen_l,
			ctx_ps->privKey_pu->crtPrivKey_s.privExpP_pau8,
			ctx_ps->privKey_pu->crtPrivKey_s.privExpQLen_l,
			ctx_ps->privKey_pu->crtPrivKey_s.privExpQ_pau8,
			&ctx_ps->qInv_aL[0],
			mpiM_paL, /* buffer m and s are the same! */
			mpiS_paL );
#else
	/* Step (1): Check 0 <= m <= n-1 [in rba_BCL_PkC_GigaEXP_PrivPowPrepare()] */
	/* Step (2): s = m^d mod n [prepare next] */
	return rba_BCL_PkC_GigaEXP_PrivPowPrepare(
			&ctx_ps->gigaExpCtx_s,
			ctx_ps->privKey_pu->privKey_s.privExpLen_l,
			ctx_ps->privKey_pu->privKey_s.privExp_pau8,
			mpiM_paL,
			mpiS_paL );
#endif
}


rba_BCL_Ret_t rba_BCL_PkC_Rsa_Sp1DoRun(
		rba_BCL_PkC_Rsa_Sp1Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiM_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiS_paL[] )
{
#if (rba_BCL_CONFIG_PkC_USE_GigaCrtEXP)
	/* Step (2): s = m^d mod n [running] */
	return rba_BCL_PkC_GigaEXP_CrtPrivPowRun(
				&ctx_ps->gigaExpCtx_s,
				ctx_ps->privKey_pu->crtPrivKey_s.privExpPLen_l,
				ctx_ps->privKey_pu->crtPrivKey_s.privExpP_pau8,
				ctx_ps->privKey_pu->crtPrivKey_s.privExpQLen_l,
				ctx_ps->privKey_pu->crtPrivKey_s.privExpQ_pau8,
				&ctx_ps->qInv_aL[0],
				mpiM_paL,
				mpiS_paL );
#else
	/* Step (2): s = m^d mod n [running] */
	return rba_BCL_PkC_GigaEXP_PrivPowRun(
				&ctx_ps->gigaExpCtx_s,
				ctx_ps->privKey_pu->privKey_s.privExpLen_l,
				ctx_ps->privKey_pu->privKey_s.privExp_pau8,
				mpiM_paL,
				mpiS_paL );
#endif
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