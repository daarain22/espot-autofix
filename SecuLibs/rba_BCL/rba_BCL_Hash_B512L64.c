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
 * $Name______:rba_BCL_Hash_B512L64$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: B512L64.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Common parts for B512L64 family.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *	   <robert.szerwinski@de.bosch.com>
 * 
 * This source file contains all functions that are common
 * for all hash functions that have a 512 bit block length
 * and 64 bit length tag, such as RIPEMD, SHA1 and SHA2.
 */
#include "rba_BCL_Hash_B512L64.h"
#include "rba_BCL_Core_au8lib.h"
#include "rba_BCL_Core_au32lib.h"


/************************************************************
 * Private type definitions
 */


/************************************************************
 * C preprocessor definitions
 */

/*! Block length, in bytes */
#define BLOCK_LEN_l	((size_t)64)


/************************************************************
 * Private declarations
 */

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
 
/*!
 * \brief Add 0x80{00}*L64 padding and update state.
 * 	\param[in,out] ctx_ps		Pointer to context.
 * 	\param[in] descr_ps			Pointer to descriptor.
 * 	\return #rba_BCL_RET_OK						On success.
 * 	\return #rba_BCL_ERR_INPUT_LEN		If input length exceeds
 * 										maximum.
 *
 * Add padding to message buffer \a ctx_ps->msgBuf_au32, that
 * has length 64. The number of valid bytes, fill_l, in
 * \a ctx_ps->msgBuf_au32 is defined by \a ctx_ps->totalLen_au32[1]
 * mod 64. The caller has to take care that 0 <= fill_l < 64 is
 * fulfilled.
 *
 * The padding scheme is the following: append one 0x80 byte,
 * followed by zero or more 0x00 bytes, followed by a 64 bit
 * length tag. Depending on the fill state of the message buffer,
 * this will result in one or two blocks of padding. Each block
 * will be compressed using a call of the compression function
 * in \a descr_ps.
 *
 * If the total input length exceeds the input bound
 * 2^64-1 bits or any of the previous Update calls tried
 * to hash more than 0xffffffff bytes in one chunk,
 * #rba_BCL_ERR_INPUT_LEN will be returned and the state
 * is invalid.
 * If the operation was successful, #rba_BCL_RET_OK will be
 * returned.
 */
static
rba_BCL_Ret_t rba_BCL_Hash_B512L64_AddPadding(
		rba_BCL_Hash_B512L64_AbstractCtx_st *ctx_ps,
		const rba_BCL_Hash_B512L64_Descr_st *descr_ps );


/************************************************************
 * Private implementation
 */

static
rba_BCL_Ret_t rba_BCL_Hash_B512L64_AddPadding(
		rba_BCL_Hash_B512L64_AbstractCtx_st *ctx_ps,
		const rba_BCL_Hash_B512L64_Descr_st *descr_ps )
{
	/* MISRA RULE 11.4 VIOLATION: cast necessary and alignment always valid */
	uint8 *msgBuf_pau8 = (uint8 *)&ctx_ps->msgBuf_au32[0];
	size_t fill_l, avail_l;
	uint32 low_u32, high_u32;
	boolean morePadding_b = TRUE;
	rba_BCL_Ret_t ret = rba_BCL_RET_OK;


    /* check total length:
     * 	1) error in Update call will be signalised by totalLen_au32[0] == 0xffffffff
     * 	2) for length restriction: support max. 2^64-1 BITS of input
     */
    if( (uint32)(ctx_ps->totalLen_au32[0] >> 29) != (uint32)0)
    {
    	ret = rba_BCL_ERR_INPUT_LEN;
    }

    if( rba_BCL_RET_OK == ret )
    {
    	fill_l  = (size_t)(ctx_ps->totalLen_au32[1] % (uint32)BLOCK_LEN_l);

    	/* add one 0x80 byte */
    	msgBuf_pau8[fill_l] = (uint8)0x80U;
    	fill_l++;

    	do
    	{
    		avail_l = BLOCK_LEN_l - fill_l;

    		/* add length tag in right-most 8 bytes
    		 * if we have enough space
    		 */
    		if( avail_l >= (size_t)8 )
    		{
    			/* compute totalLen in bits */
    			high_u32 = (uint32)(ctx_ps->totalLen_au32[0] << 3)
    							+ (uint32)(ctx_ps->totalLen_au32[1] >> 29);
    			low_u32  = (uint32)(ctx_ps->totalLen_au32[1] << 3);

    			if( descr_ps->endianLittle_b )
    			{
    				ctx_ps->msgBuf_au32[(BLOCK_LEN_l/4U)-1] = rba_BCL_Core_ENDIAN_H2L_U32( high_u32 );
    				ctx_ps->msgBuf_au32[(BLOCK_LEN_l/4U)-2] = rba_BCL_Core_ENDIAN_H2L_U32( low_u32 );
    			}
    			else
    			{
    				ctx_ps->msgBuf_au32[(BLOCK_LEN_l/4U)-1] = rba_BCL_Core_ENDIAN_H2B_U32( low_u32 );
    				ctx_ps->msgBuf_au32[(BLOCK_LEN_l/4U)-2] = rba_BCL_Core_ENDIAN_H2B_U32( high_u32 );
    			}

    			avail_l -= (size_t)8;
       			morePadding_b = FALSE;
    		}

    		/* add zero or more 0x00 bytes */
    		rba_BCL_Core_Au8Lib_SetI( avail_l, &msgBuf_pau8[fill_l], (uint8)0);

    		/* compress msgBuf */
    		descr_ps->Compress_pf( ctx_ps, &ctx_ps->msgBuf_au32[0] );
    		fill_l = (size_t)0;
    	}
    	while( morePadding_b );
    }

    return ret;
}


/************************************************************
 * Public implementation
 */

void rba_BCL_Hash_B512L64_Update(
		rba_BCL_Hash_B512L64_AbstractCtx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		const rba_BCL_Hash_B512L64_Descr_st *descr_ps )
{
	/* MISRA RULE 11.4 VIOLATION: cast necessary and alignment always valid */
	uint8 *msgBuf_pau8 = (uint8 *)&ctx_ps->msgBuf_au32[0];
	size_t fill_l;					/* number of bytes in msgBuf_pau8 that are valid */
	size_t remain_l;				/* remaining bytes, from buffer and input */
	size_t offset_l;				/* current position in input buffer */
	uint32 carry_u32;


	fill_l = (size_t)(ctx_ps->totalLen_au32[1] % (uint32)(BLOCK_LEN_l));
	remain_l = inputLen_l + fill_l;
	offset_l = (size_t)0;

	/* update number of processed bytes */
	carry_u32 = rba_BCL_Core_Au32Lib_AddL(
				2,
				&ctx_ps->totalLen_au32[0],
				&ctx_ps->totalLen_au32[0],
				inputLen_l );

	/* check and raise error flag if we have an (unlikely) 64 bit counter overflow above */
	if( carry_u32 != (uint32)0 )
	{
		ctx_ps->totalLen_au32[0] = (uint32)0xffffffffU;
	}



	 /* Optimised route: process input directly.
	  * 		Eligible only if caller uses uint32-aligned input
	  * 		and message buffer is empty.
	  * 		This also requires that adding multiples of block length
	  * 		to uint32-aligned data also produces uint32-aligned
	  * 		data.
	  */
	if( (fill_l == (size_t)0) && rba_BCL_Core_Au8Lib_IsAu32Aligned( inputLen_l, input_pau8 ))
	{
		while( remain_l >= BLOCK_LEN_l )
		{
			/* MISRA RULE 11.4 VIOLATION: cast necessary and alignment checked by rba_BCL_Core_Au8Lib_IsAu32Aligned above */
			descr_ps->Compress_pf( ctx_ps, (const uint32 *)&input_pau8[inputLen_l - remain_l] );
			remain_l -= BLOCK_LEN_l;
		}
		offset_l = inputLen_l - remain_l;
	}

    /*
     * Fill buffer and process full blocks
     */
    while( remain_l >= BLOCK_LEN_l )
    {
    	rba_BCL_Core_Au8Lib_Set( BLOCK_LEN_l-fill_l, &msgBuf_pau8[fill_l], &input_pau8[offset_l] );
		descr_ps->Compress_pf( ctx_ps, &ctx_ps->msgBuf_au32[0] );
		remain_l -= BLOCK_LEN_l;
		offset_l += BLOCK_LEN_l-fill_l;
		fill_l   = (size_t)0;
    }

    /*
     * fill buffer with remaining bytes
     */
    rba_BCL_Core_Au8Lib_Set( remain_l-fill_l, &msgBuf_pau8[fill_l], &input_pau8[offset_l] );
}


rba_BCL_Ret_t rba_BCL_Hash_B512L64_Finish(
	/*@unique@*/ rba_BCL_Hash_B512L64_AbstractCtx_st *ctx_ps,
	const size_t digestLen_l,
	/*@out@*/ uint8 digest_pau8[],
	const rba_BCL_Hash_B512L64_Descr_st *descr_ps,
	const uint32 state_pau32[] )
{
	const size_t maxDigestLen_l = (size_t)(descr_ps->digestLen_u8);
	rba_BCL_Ret_t ret = rba_BCL_RET_OK;


	/* check parameter: digestLen_l */
	if( digestLen_l > maxDigestLen_l )
	{
		ret = rba_BCL_ERR_INVALID;
	}

	/* add padding */
	if( rba_BCL_RET_OK == ret )
	{
		ret = rba_BCL_Hash_B512L64_AddPadding(
				ctx_ps,
				descr_ps );
	}

	if( rba_BCL_RET_OK == ret )
    {
    	/* truncate and build digest value from state */
		if( descr_ps->endianLittle_b )
		{
			rba_BCL_Core_Au8Lib_Au32H2L( digestLen_l, digest_pau8, state_pau32 );
		}
		else
		{
			rba_BCL_Core_Au8Lib_Au32H2B( digestLen_l, digest_pau8, state_pau32 );
		}

#if (rba_BCL_CONFIG_CHECK_MIN_TAG_LEN == 1)
		/* enforce minimum digest length = 1/2 * full digest length */
		if( digestLen_l < (maxDigestLen_l /2U))
		{
			ret = rba_BCL_ERR_TAG_LEN;
		}
#endif
    }

    return ret;
}

#define rba_BCL_Hash_STOP_SEC_CODE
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
 * AR40.3.0.0; 0     20.06.2013 SW84FE
 *   adapted file created with new rba_BCL generator 2.5.0 Pre3
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
