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
 * $Name______:rba_BCL_Mac_CbcmacCal$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************
 * $Id: CbcmacCal.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Common parts for CBCMAC based MACs,
 *	  using the block cipher CAL.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH 
 *	   <robert.szerwinski@de.bosch.com>
 *
 * Source file for the common parts for all CBC-MAC
 * based MAC constructions.
 * This implementation of CBC-MAC uses block cipher
 * primitives via the abstract interface (CAL).
 */
#include "rba_BCL_Mac_CbcmacCal_core.h"
#include "rba_BCL_Core_au8lib.h"

#define rba_BCL_Mac_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

void rba_BCL_Mac_CbcmacCal_Start(
		rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps,
		/*@unused@*/ const size_t totalInputLen_l )
{
	rba_BCL_Core_PARAM_UNUSED(totalInputLen_l);	/* not an offline mode */


	/* Reset CBCMAC state
	 *  - CV is all-zero
	 *  	(wipe whole buffer so that the compiler may choose
	 *  	to inline the SetI loop)
	 * 	- cvXorMsg is "empty", i.e., equal to CV
	 */
	ctx_ps->msgOffset_l = (size_t)0;
	rba_BCL_Core_Au8Lib_SetI( rba_BCL_Blkc_Cal_MAX_BLOCK_LEN , &ctx_ps->cvXorMsg_au8[0], (uint8)0 );
}



void rba_BCL_Mac_CbcmacCal_Update(
		rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[] )
{
	size_t fill_l;			/* number of bytes in cvXorMsg_pau8 that are valid */
	size_t remain_l;		/* remaining bytes, from buffer and input */
	size_t offset_l;		/* current position in input buffer */
	size_t blockLen_l;		/* block length of underlying block cipher */
	uint8 *cvXorMsg_pau8 = &ctx_ps->cvXorMsg_au8[0];	/* shortcut */


	blockLen_l = rba_BCL_Blkc_Cal_GetBlockLen( &ctx_ps->blkcCtx_u );
	fill_l	 = ctx_ps->msgOffset_l;
	remain_l = inputLen_l + fill_l;
	offset_l = (size_t)0;


    /*
     * Fill buffer and process all full blocks, except the last one
     */
    while( remain_l > blockLen_l )
    {
    	rba_BCL_Core_Au8Lib_Xor(
    			blockLen_l-fill_l,
    			&cvXorMsg_pau8[fill_l],
    			&cvXorMsg_pau8[fill_l],
    			&input_pau8[offset_l] );
		rba_BCL_Blkc_Cal_Encrypt( &ctx_ps->blkcCtx_u, &ctx_ps->cvXorMsg_au8[0], &ctx_ps->cvXorMsg_au8[0] );

		remain_l -= blockLen_l;
		offset_l += blockLen_l-fill_l;
		fill_l   = (size_t)0;
    }

    /*
     * fill buffer with remaining bytes
     */
	rba_BCL_Core_Au8Lib_Xor(
			remain_l-fill_l,
			&cvXorMsg_pau8[fill_l],
			&cvXorMsg_pau8[fill_l],
			&input_pau8[offset_l] );

	ctx_ps->msgOffset_l = remain_l;
}


size_t rba_BCL_Mac_CbcmacCal_GetTagLen(
	    const rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps )
{
	return rba_BCL_Blkc_Cal_GetBlockLen( &ctx_ps->blkcCtx_u );
}

size_t rba_BCL_Mac_CbcmacCal_GetBlockLen(
	    const rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps )
{
	return rba_BCL_Mac_CbcmacCal_GetTagLen( ctx_ps );
}

size_t rba_BCL_Mac_CbcmacCal_GetKeyLen(
	    const rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps )
{
	return rba_BCL_Blkc_Cal_GetKeyLen( &ctx_ps->blkcCtx_u );
}

#define rba_BCL_Mac_STOP_SEC_CODE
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
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/