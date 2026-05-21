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
 * $Name______:rba_BCL_Mac_CmacCalv00$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/





















































































































/****************************************************************
 * $Id: bafc5b79115f795c738bd56d9cd521b6caaeabd7 $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief CMAC, using the block cipher CAL.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *	   <robert.szerwinski@de.bosch.com>
 *
 * Source file for NIST's CMAC, as defined in
 * 		"SP800-38B: The CMAC mode for Authentication.",
 * 		National Institute of Standards and Technology, 2005.
 * This is equivalent to OMAC1. For the original OMAC as in
 * 		"OMAC: One-Key CBC MAC", Iwata and Kurosawa, 2003.
 * see the OMAC implementation.
 *
 * This variant of CMAC uses block cipher primitives via the
 * abstract interface (CAL).
 * Furthermore, it stores the two sub-keys K1 and K2 in its
 * context to speed up small message and a high number
 * of messages.
 */



















#include "rba_BCL_Mac_CmacCalv00.h"
#include "rba_BCL_Core_au8lib.h"


/*!
 * \brief Irreducible polynomial for multiplication by x for
 *        block length 64 bits.
 *
 * Least significant byte of polynomial for
 * multiplication by x, for 64 bit ciphers, e.g. DES.
 */
#define POLY_R64_u8		((uint8)0x1B)


/*!
 * \brief Irreducible polynomial for multiplication by x for
 *        block length 128 bits.
 *
 * Least significant byte of polynomial for
 * multiplication by x, for 128 bit ciphers, e.g. AES.
 */
#define POLY_R128_u8		((uint8)0x87)



#define rba_BCL_Mac_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   

rba_BCL_Ret_t rba_BCL_Mac_CmacCalv00_Init(
		rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
		const rba_BCL_Cal_Id_t blkcId )
{
	rba_BCL_Blkc_Cal_Ctx_ut *blkcCtx_pu = &ctx_ps->cbcmacCtx_s.blkcCtx_u;
	size_t blockLen_l;
	rba_BCL_Ret_t ret;


	ret = rba_BCL_Blkc_Cal_Factory( blkcCtx_pu, blkcId );
	if( rba_BCL_RET_OK == ret )
	{
		/* we only support 64 and 128 bits */
		blockLen_l = rba_BCL_Blkc_Cal_GetBlockLen( blkcCtx_pu );
		if( (blockLen_l != (size_t)(128/8))
				&& (blockLen_l != (size_t)(64/8)))
		{
			ret = rba_BCL_ERR_INVALID;
		}
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_Mac_CmacCalv00_SetupKey(
		rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
		const size_t keyLen_l,
		const uint8 key_pau8[] )
{
	uint8 poly_u8, mask_u8;
	size_t blockLen_l;
	rba_BCL_Ret_t ret = rba_BCL_RET_OK;
	/* shortcuts */
	rba_BCL_Blkc_Cal_Ctx_ut *blkcCtx_pu = &ctx_ps->cbcmacCtx_s.blkcCtx_u;
	uint8 *k1_pau8 = &ctx_ps->k1_au8[0];
	uint8 *k2_pau8 = &ctx_ps->k2_au8[0];


	blockLen_l = rba_BCL_Blkc_Cal_GetBlockLen( blkcCtx_pu );

	/* check key length: needs to fit to underlying cipher */
	if( keyLen_l != rba_BCL_Blkc_Cal_GetKeyLen( blkcCtx_pu ))
	{
		ret = rba_BCL_ERR_KEY_LEN;
	}

	if( rba_BCL_RET_OK == ret )
	{
		/* key block cipher */
		rba_BCL_Blkc_Cal_KeySchedule( blkcCtx_pu, key_pau8 );

		/* compute L = Enc_k( 00..0 ) */
		rba_BCL_Core_Au8Lib_SetI( blockLen_l, &ctx_ps->k2_au8[0], (uint8)0 );
		rba_BCL_Blkc_Cal_Encrypt( blkcCtx_pu, &ctx_ps->k2_au8[0], &ctx_ps->k2_au8[0] );

		/* compute sub-keys K1 and K2
		 * 	- we know a POLY for 64 and 128 bit block length
		 *  - Shifting words will depend on the endianess of the platform.
		 *    To save effort (and code segment space) for endianess conversion
		 *    on little endian systems, use Au8Lib instead of Au32Lib although
		 *    this will result in byte memory accesses.
		 */
		if( blockLen_l == (size_t)(64/8))
		{
			poly_u8 = POLY_R64_u8;
		}
		else
		{
			poly_u8 = POLY_R128_u8;
		}

		/* compute K1 = L*x mod POLYn */
	    mask_u8 = (poly_u8 * rba_BCL_Core_Au8Lib_Shl1( blockLen_l, k1_pau8, k2_pau8 ));
	    k1_pau8[blockLen_l-1] ^= mask_u8;


	    /* compute K2 = K1*x mod POLYn */
	    mask_u8 = (poly_u8 * rba_BCL_Core_Au8Lib_Shl1( blockLen_l, k2_pau8, k1_pau8 ));
	    k2_pau8[blockLen_l-1] ^= mask_u8;

	}


	return ret;
}


rba_BCL_Ret_t rba_BCL_Mac_CmacCalv00_Finish(
	    rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
	    const size_t tagLen_l,
	    uint8 tag_pau8[],
	    const boolean generateNotVerify_b )
{
	rba_BCL_Blkc_Cal_Ctx_ut *blkcCtx_pu = &ctx_ps->cbcmacCtx_s.blkcCtx_u;
	uint8 *cvXorMsg_pau8 = &ctx_ps->cbcmacCtx_s.cvXorMsg_au8[0];
	uint8 *ki_pau8;
	size_t fill_l, blockLen_l;
	rba_BCL_Ret_t ret = rba_BCL_RET_OK;


	fill_l = ctx_ps->cbcmacCtx_s.msgOffset_l;
	blockLen_l = rba_BCL_Blkc_Cal_GetBlockLen( blkcCtx_pu );


	/*
	 * check inputs
	 */
	if( tagLen_l > blockLen_l )
	{
		ret = rba_BCL_ERR_INVALID;
	}
#if (rba_BCL_CONFIG_CHECK_MIN_TAG_LEN == 1)
	if( tagLen_l < (size_t)(64/8))
	{
		/* This is the minimum required by NIST SP800-38B, sect. A.2 */
		ret = rba_BCL_ERR_TAG_LEN;
	}
#endif

	if( rba_BCL_RET_OK == ret )
	{
		/*
		 * apply padding (if needed)
		 * apply whitening with one of the subkeys K1 or K2
		 */
		if( fill_l == blockLen_l )
		{
			/* no padding needed */
			/* use K1 */
			ki_pau8 = &ctx_ps->k1_au8[0];
		}
		else
		{
			/* padding needed- actually, need to insert the 0x80 byte only */
			cvXorMsg_pau8[fill_l] ^= (uint8)0x80U;
			/* use K2 */
			ki_pau8 = &ctx_ps->k2_au8[0];
		}
		rba_BCL_Core_Au8Lib_Xor( blockLen_l, cvXorMsg_pau8, cvXorMsg_pau8, ki_pau8 );

		/* compute tag */
		rba_BCL_Blkc_Cal_Encrypt( blkcCtx_pu, cvXorMsg_pau8, cvXorMsg_pau8 );

		/* output tag or compare to reference, depending on generateNotVerify_b */
		if( generateNotVerify_b )
		{
			rba_BCL_Core_Au8Lib_Set( tagLen_l, tag_pau8, cvXorMsg_pau8 );
		}
		else
		{
			if( 0 != rba_BCL_Core_Au8Lib_Cmp( tagLen_l, tag_pau8, cvXorMsg_pau8 ))
			{
				ret = rba_BCL_ERR_VERIFICATION_FAIL;
			}
		}
	}


	return ret;
}

#define rba_BCL_Mac_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   

#if (rba_BCL_CONFIG_Mac_WITH_CAL == 1)

#define rba_BCL_Mac_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"   

const rba_BCL_Mac_Cal_Descr_st rba_BCL_Mac_CmacCalv00_calDescr_s =
{
	rba_BCL_Cal_MAKE_CAL_DESCR_S( (uint8)0x00U,	sizeof(rba_BCL_Mac_CmacCalv00_Ctx_st), "CMAC[00]" ),
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Mac_Cal_Init_pft)&rba_BCL_Mac_CmacCalv00_Init,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Mac_Cal_SetupKey_pft)&rba_BCL_Mac_CmacCalv00_SetupKey,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Mac_Cal_Start_pft)&rba_BCL_Mac_CbcmacCal_Start,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Mac_Cal_Update_pft)&rba_BCL_Mac_CbcmacCal_Update,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Mac_Cal_Finish_pft)&rba_BCL_Mac_CmacCalv00_Finish,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Mac_Cal_GetTagLen_pft)&rba_BCL_Mac_CbcmacCal_GetTagLen,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Mac_Cal_GetBlockLen_pft)&rba_BCL_Mac_CbcmacCal_GetBlockLen,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Mac_Cal_GetKeyLen_pft)&rba_BCL_Mac_CbcmacCal_GetKeyLen
};

#define rba_BCL_Mac_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

#endif /* (rba_BCL_CONFIG_Mac_WITH_CAL == 1) */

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
 * $
 **********************************************************************************************************************
</BASDKey>
*/