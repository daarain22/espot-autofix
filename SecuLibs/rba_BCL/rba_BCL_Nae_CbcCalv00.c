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
 * $Name______:rba_BCL_Nae_CbcCalv00$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************
 * $Id: CbcCalv00.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CBC Mode of Operation using block cipher CAL.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH 
 *         <robert.szerwinski@de.bosch.com>
 *
 * Source file for cipher block chaining (CBC) mode of operation, as
 * standardised in SP800-38A:2001, sect. 6.2.
 * 	- NIST. Special Publication (SP) 800-38A: Recommendation for Block Cipher
 * 	  Modes of Operation, Methods and Techniques. December 2001.
 *
 * This variant uses block cipher CAL to access the underlying block cipher.
 */
#include "rba_BCL_Nae_CbcCalv00.h"
#include "rba_BCL_Nae_padding.h"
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


/************************************************************
 * Private implementation
 */


/************************************************************
 * Public implementation
 */

#define rba_BCL_Nae_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"	 
 
rba_BCL_Ret_t rba_BCL_Nae_CbcCalv00_Init(
		/*@out@*/ rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps,
		const rba_BCL_Cal_Id_t underlyingId,
		/*@null@*/ rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu )
{
	rba_BCL_Ret_t ret;
	rba_BCL_Cal_Id_t blkcId;


	/* only strip off padding bits- and let rba_BCL_Blkc_Cal_Factory check the rest */
	blkcId = underlyingId & (~rba_BCL_Cal_ID_MASK_NAE);
	ret = rba_BCL_Blkc_Cal_Factory( &ctx_ps->blkcCtx_u, blkcId);
	if( rba_BCL_RET_OK == ret)
	{
		ctx_ps->drbgCtx_pu = drbgCtx_pu;
		ctx_ps->paddingId = underlyingId & rba_BCL_Cal_ID_NAE_PADMASK;
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_Nae_CbcCalv00_SetupKey(
		rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps,
		const size_t keyLen_l,
		const uint8 key_pau8[] )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_KEY_LEN;
	size_t refKeyLen_l;


	refKeyLen_l = rba_BCL_Nae_CbcCalv00_GetKeyLen( ctx_ps );
	if( refKeyLen_l == keyLen_l )
	{
		rba_BCL_Blkc_Cal_KeySchedule( &ctx_ps->blkcCtx_u, key_pau8 );
		ret = rba_BCL_RET_OK;
	}

	return ret;
}


size_t rba_BCL_Nae_CbcCalv00_GetBlockLen(
		const rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps )
{
	return rba_BCL_Blkc_Cal_GetBlockLen( &ctx_ps->blkcCtx_u );
}


size_t rba_BCL_Nae_CbcCalv00_GetKeyLen(
		const rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps )
{
	return rba_BCL_Blkc_Cal_GetKeyLen( &ctx_ps->blkcCtx_u );
}


size_t rba_BCL_Nae_CbcCalv00_GetNonceLen(
		const rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps )
{
	return rba_BCL_Nae_CbcCalv00_GetBlockLen( ctx_ps );
}


rba_BCL_Ret_t rba_BCL_Nae_CbcCalv00_EncryptStart(
		rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps,
		const size_t nonceLen_l,
		const uint8 nonce_pau8[],
		/*@unused@*/ const size_t totalInputLen_l )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_INVALID;
	size_t blockLen_l;
	rba_BCL_Core_PARAM_UNUSED(totalInputLen_l);	/* not an offline mode */


	blockLen_l = rba_BCL_Blkc_Cal_GetBlockLen( &ctx_ps->blkcCtx_u);
	if( nonceLen_l >= blockLen_l )
	{
#if (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1)
		ctx_ps->outBufFill_l = 0U;
#endif /* (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1) */
		rba_BCL_Core_Au8Lib_Set( blockLen_l, &ctx_ps->cv_au8[0], nonce_pau8 );
		ret = rba_BCL_RET_OK;
	}

	return ret;
}


void rba_BCL_Nae_CbcCalv00_EncryptUpdate(
		rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] )
{
	size_t blockLen_l, offset_l;
	/* shortcuts */
	uint8 *cv_pau8 = &ctx_ps->cv_au8[0];


	blockLen_l = rba_BCL_Blkc_Cal_GetBlockLen( &ctx_ps->blkcCtx_u );
	for( offset_l = 0U; offset_l < inputLen_l; offset_l += blockLen_l )
	{
		rba_BCL_Core_Au8Lib_Xor( blockLen_l, cv_pau8, cv_pau8, &input_pau8[offset_l] );
		rba_BCL_Blkc_Cal_Encrypt( &ctx_ps->blkcCtx_u, cv_pau8, cv_pau8 );
		rba_BCL_Core_Au8Lib_Set( blockLen_l, &output_pau8[offset_l], cv_pau8 );
	}
	*outputLen_pl = inputLen_l;
}


rba_BCL_Ret_t rba_BCL_Nae_CbcCalv00_EncryptFinish(
		rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_INPUT_LEN;
	size_t blockLen_l, fill_l;
	/* shortcuts */
	uint8 *cv_pau8 = &ctx_ps->cv_au8[0];
	uint8 *buf_pau8 = &ctx_ps->buf_au8[0];


	blockLen_l = rba_BCL_Blkc_Cal_GetBlockLen( &ctx_ps->blkcCtx_u );

	if( inputLen_l < blockLen_l)
	{
		rba_BCL_Core_Au8Lib_Set( inputLen_l, buf_pau8, input_pau8 );
		fill_l = inputLen_l;

		ret = rba_BCL_Nae_Padding_PadBlock(
				ctx_ps->paddingId, ctx_ps->drbgCtx_pu,
				blockLen_l, &fill_l, buf_pau8 );

		if( fill_l > 0U )	/* fill_l == blockLen_l */
		{
			rba_BCL_Core_Au8Lib_Xor( blockLen_l, cv_pau8, cv_pau8, buf_pau8 );
			rba_BCL_Blkc_Cal_Encrypt( &ctx_ps->blkcCtx_u, cv_pau8, cv_pau8 );
			rba_BCL_Core_Au8Lib_Set( blockLen_l, output_pau8, cv_pau8 );
		}
		*outputLen_pl = fill_l;
	}

	return ret;
}


#if (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1)

rba_BCL_Ret_t rba_BCL_Nae_CbcCalv00_DecryptStart(
		rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps,
		const size_t nonceLen_l,
		const uint8 nonce_pau8[],
		const size_t totalInputLen_l )
{
	return rba_BCL_Nae_CbcCalv00_EncryptStart(
			ctx_ps,
			nonceLen_l, nonce_pau8,
			totalInputLen_l );
}



void rba_BCL_Nae_CbcCalv00_DecryptUpdate(
		rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] )
{
	size_t blockLen_l, inOffset_l, outOffset_l, fill_l;
	/* shortcuts */
	uint8 *cv_pau8 = &ctx_ps->cv_au8[0];
	uint8 *buf_pau8 = &ctx_ps->buf_au8[0];
	uint8 *outBuf_pau8 = &ctx_ps->outBuf_au8[0];


	blockLen_l = rba_BCL_Blkc_Cal_GetBlockLen( &ctx_ps->blkcCtx_u );

	fill_l = ctx_ps->outBufFill_l;	/* 0 or blockLen_l */
	outOffset_l = 0U;
	for( inOffset_l = 0U; inOffset_l < inputLen_l; inOffset_l += blockLen_l )
	{
		rba_BCL_Core_Au8Lib_Set( blockLen_l, buf_pau8, &input_pau8[inOffset_l]);
		if( fill_l > 0U)	/* fill_l == blockLen_l */
		{
			rba_BCL_Core_Au8Lib_Set( blockLen_l, &output_pau8[outOffset_l], outBuf_pau8 );
			outOffset_l += blockLen_l;
		}
		rba_BCL_Blkc_Cal_Decrypt( &ctx_ps->blkcCtx_u, buf_pau8, outBuf_pau8 );
		rba_BCL_Core_Au8Lib_Xor( blockLen_l, outBuf_pau8, outBuf_pau8, cv_pau8 );
		rba_BCL_Core_Au8Lib_Set( blockLen_l, cv_pau8, buf_pau8 );
		fill_l = blockLen_l;
	}
	*outputLen_pl = outOffset_l;
	ctx_ps->outBufFill_l = fill_l;
}



rba_BCL_Ret_t rba_BCL_Nae_CbcCalv00_DecryptFinish(
		/* MISRA RULE 16.7 VIOLATION: no const qualifier for Nae interface consistency */
		rba_BCL_Nae_CbcCalv00_Ctx_st *ctx_ps,
		const size_t inputLen_l,
		/*@null@*/ /*@unused@*/ const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] )
{
	rba_BCL_Ret_t ret = rba_BCL_RET_OK;
	size_t fill_l, blockLen_l;
	/* shortcuts */
	uint8 *outBuf_pau8 = &ctx_ps->outBuf_au8[0];
	rba_BCL_Core_PARAM_UNUSED(input_pau8);	/* inputLen_l == 0U */


	blockLen_l = rba_BCL_Blkc_Cal_GetBlockLen( &ctx_ps->blkcCtx_u );
	fill_l = ctx_ps->outBufFill_l;
	if((fill_l != blockLen_l) || (inputLen_l != 0U))
	{
		ret = rba_BCL_ERR_INPUT_LEN;
	}
	if( rba_BCL_RET_OK == ret )
	{
		/* remove padding */
		ret = rba_BCL_Nae_Padding_RemovePadding(
				ctx_ps->paddingId,
				&fill_l, outBuf_pau8 );
		rba_BCL_Core_Au8Lib_Set( fill_l, output_pau8, outBuf_pau8 );
		*outputLen_pl = fill_l;
	}

	return ret;
}

#endif /* (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1) */

#define rba_BCL_Nae_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"	

#if (rba_BCL_CONFIG_Nae_WITH_CAL == 1)

#define rba_BCL_Nae_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"	

const rba_BCL_Nae_Cal_Descr_st rba_BCL_Nae_CbcCalv00_calDescr_s =
{
		rba_BCL_Cal_MAKE_CAL_DESCR_S( 0x00, sizeof(rba_BCL_Nae_CbcCalv00_Ctx_st), "CBC[00]" ),
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_Init_pft)&rba_BCL_Nae_CbcCalv00_Init,
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_SetupKey_pft)&rba_BCL_Nae_CbcCalv00_SetupKey,
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_CryptStart_pft)&rba_BCL_Nae_CbcCalv00_EncryptStart,
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_CryptUpdate_pft)&rba_BCL_Nae_CbcCalv00_EncryptUpdate,
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_CryptFinish_pft)&rba_BCL_Nae_CbcCalv00_EncryptFinish,
#  if (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1)
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_CryptUpdate_pft)&rba_BCL_Nae_CbcCalv00_DecryptUpdate,
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_CryptFinish_pft)&rba_BCL_Nae_CbcCalv00_DecryptFinish,
#  endif /* (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1) */
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_Getter_pft)&rba_BCL_Nae_CbcCalv00_GetBlockLen,
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_Getter_pft)&rba_BCL_Nae_CbcCalv00_GetKeyLen,
		/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
		(rba_BCL_Nae_Cal_Getter_pft)&rba_BCL_Nae_CbcCalv00_GetNonceLen,
};

#define rba_BCL_Nae_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#endif /* (rba_BCL_CONFIG_Nae_WITH_CAL == 1) */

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