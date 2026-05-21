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
 * $Name______:rba_BCL_Nae_calnae$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calnae.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for Non-Authenticated Encryption Mechanisms.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains all functions of the abstract Non-Authenticated
 * Encryption (NAE) mechanisms interface that are not inlined.
 */
#include "rba_BCL_Nae_calnae.h"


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
 
#define rba_BCL_Nae_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"	 

const
rba_BCL_Cal_DescrTabEntry_st rba_BCL_Nae_Cal_descrTable_as[] =
{
	/*
	 * ECB mode, based on CAL Blkc
	 */
#if (rba_BCL_CONFIG_Nae_WITH_EcbCalv00 == 1)
#  if (rba_BCL_CONFIG_Blkc_WITH_Aes128 == 1)
	{ (rba_BCL_Cal_ID_NAE_Ecb | rba_BCL_Cal_ID_NAE_PadZero | rba_BCL_Cal_ID_BLKC_Aes128),
				&rba_BCL_Nae_EcbCalv00_calDescr_s.genDescr_s },
	{ (rba_BCL_Cal_ID_NAE_Ecb | rba_BCL_Cal_ID_NAE_PadPkcs5 | rba_BCL_Cal_ID_BLKC_Aes128),
				&rba_BCL_Nae_EcbCalv00_calDescr_s.genDescr_s },
	{ (rba_BCL_Cal_ID_NAE_Ecb | rba_BCL_Cal_ID_NAE_PadIsoZero | rba_BCL_Cal_ID_BLKC_Aes128),
				&rba_BCL_Nae_EcbCalv00_calDescr_s.genDescr_s },
	{ (rba_BCL_Cal_ID_NAE_Ecb | rba_BCL_Cal_ID_NAE_PadIsoRand | rba_BCL_Cal_ID_BLKC_Aes128),
				&rba_BCL_Nae_EcbCalv00_calDescr_s.genDescr_s },
#  endif
#endif

	/*
	 * CBC mode, based on CAL Blkc
	 */
#if (rba_BCL_CONFIG_Nae_WITH_CbcCalv00 == 1)
#  if (rba_BCL_CONFIG_Blkc_WITH_Aes128 == 1)
	{ (rba_BCL_Cal_ID_NAE_Cbc | rba_BCL_Cal_ID_NAE_PadZero | rba_BCL_Cal_ID_BLKC_Aes128),
				&rba_BCL_Nae_CbcCalv00_calDescr_s.genDescr_s },
	{ (rba_BCL_Cal_ID_NAE_Cbc | rba_BCL_Cal_ID_NAE_PadPkcs5 | rba_BCL_Cal_ID_BLKC_Aes128),
				&rba_BCL_Nae_CbcCalv00_calDescr_s.genDescr_s },
	{ (rba_BCL_Cal_ID_NAE_Cbc | rba_BCL_Cal_ID_NAE_PadIsoZero | rba_BCL_Cal_ID_BLKC_Aes128),
				&rba_BCL_Nae_CbcCalv00_calDescr_s.genDescr_s },
	{ (rba_BCL_Cal_ID_NAE_Cbc | rba_BCL_Cal_ID_NAE_PadIsoRand | rba_BCL_Cal_ID_BLKC_Aes128),
				&rba_BCL_Nae_CbcCalv00_calDescr_s.genDescr_s },
#  endif
#endif

	/*
	 * CTR32 mode, based on CAL Blkc
	 */
#if (rba_BCL_CONFIG_Nae_WITH_Ctr32Calv00 == 1)
#  if (rba_BCL_CONFIG_Blkc_WITH_Aes128 == 1)
	{ (rba_BCL_Cal_ID_NAE_Ctr32 | rba_BCL_Cal_ID_BLKC_Aes128),
				&rba_BCL_Nae_Ctr32Calv00_calDescr_s.genDescr_s },
#  endif
#endif

	{ rba_BCL_Cal_ID_INVALID, NULL_PTR }	/* terminator */
};

#define rba_BCL_Nae_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"	

#define rba_BCL_Nae_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"	

rba_BCL_Ret_t rba_BCL_Nae_Cal_Factory(
		/*@out@*/ rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id,
		/*@null@*/ rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu )
{
	const rba_BCL_Cal_DescrTabEntry_st *entry_ps;

	entry_ps = rba_BCL_Cal_FindDescrTabEntry(
					id,
					rba_BCL_Cal_ID_MASK_EXACT,
					&rba_BCL_Nae_Cal_descrTable_as[0] );
	return rba_BCL_Nae_Cal_Factory2( ctx_pu, entry_ps, drbgCtx_pu );
}


rba_BCL_Ret_t rba_BCL_Nae_Cal_Factory2(
		/*@out@*/ rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps,
		/*@null@*/ rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu )
{
	rba_BCL_Cal_Id_t underlyingId;
	rba_BCL_Ret_t ret = rba_BCL_ERR_INVALID;


	ctx_pu->descr_ps = NULL_PTR;
	if( entry_ps != NULL_PTR )
	{
		/* MISRA RULE 11.4 VIOLATION: cast necessary due to CAL abstraction */
		ctx_pu->descr_ps = (const rba_BCL_Nae_Cal_Descr_st *)(entry_ps->descr_p);
		if( ctx_pu->descr_ps->Init_pf != NULL_PTR )
		{
			underlyingId = entry_ps->id;
			/* Need to distinguish encoding for padding/no padding */
			if((underlyingId & rba_BCL_Cal_ID_NAE_NOPADMASK) == rba_BCL_Cal_ID_NAE_NOPADMASK)
			{
				underlyingId &= (~rba_BCL_Cal_ID_MASK_NAE);
			}
			underlyingId &= (~rba_BCL_Cal_ID_NAE_NOPADMASK);

			ret = ctx_pu->descr_ps->Init_pf( ctx_pu, underlyingId, drbgCtx_pu );
		}
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_Nae_Cal_SetupKey(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t keyLen_l,
		const uint8 key_pau8[] )
{
	return ctx_pu->descr_ps->SetupKey_pf(
			ctx_pu,
			keyLen_l, key_pau8 );
}


rba_BCL_Ret_t rba_BCL_Nae_Cal_EncryptStart(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t nonceLen_l,
		const uint8 nonce_pau8[],
		const size_t totalInputLen_l )
{
	return ctx_pu->descr_ps->CryptStart_pf(
			ctx_pu,
			nonceLen_l,	nonce_pau8,
			totalInputLen_l );
}


rba_BCL_Ret_t rba_BCL_Nae_Cal_EncryptFinish(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] )
{
	return ctx_pu->descr_ps->EncryptFinish_pf(
			ctx_pu,
			inputLen_l, input_pau8,
			outputLen_pl, output_pau8 );
}


#if (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1)

rba_BCL_Ret_t rba_BCL_Nae_Cal_DecryptStart(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t nonceLen_l,
		const uint8 nonce_pau8[],
		const size_t totalInputLen_l )
{
	return ctx_pu->descr_ps->CryptStart_pf(
			ctx_pu,
			nonceLen_l,	nonce_pau8,
			totalInputLen_l );
}


rba_BCL_Ret_t rba_BCL_Nae_Cal_DecryptFinish(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] )
{
	return ctx_pu->descr_ps->DecryptFinish_pf(
			ctx_pu,
			inputLen_l, input_pau8,
			outputLen_pl, output_pau8 );
}

#endif /* (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1) */



size_t rba_BCL_Nae_Cal_GetBlockLen(
		const rba_BCL_Nae_Cal_Ctx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->GetBlockLen_pf( ctx_pu );
}


size_t rba_BCL_Nae_Cal_GetKeyLen(
		const rba_BCL_Nae_Cal_Ctx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->GetKeyLen_pf( ctx_pu );
}


size_t rba_BCL_Nae_Cal_GetNonceLen(
		const rba_BCL_Nae_Cal_Ctx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->GetNonceLen_pf( ctx_pu );
}

#define rba_BCL_Nae_STOP_SEC_CODE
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