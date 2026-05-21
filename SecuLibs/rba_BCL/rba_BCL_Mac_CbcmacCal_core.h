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
 * $Name______:rba_BCL_Mac_CbcmacCal_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************
 * $Id: CbcmacCal_core.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Common parts for CBCMAC based MACs,
 *	  using the block cipher CAL.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH 
 *	   <robert.szerwinski@de.bosch.com>
 *
 * Header file for the common parts for all CBC-MAC
 * based MAC constructions.
 * This implementation of CBC-MAC uses block cipher
 * primitives via the abstract interface (CAL).
 */
#ifndef RBA_BCL_MAC_CBCMACCAL_CORE_H
#define RBA_BCL_MAC_CBCMACCAL_CORE_H

#include "rba_BCL_Blkc_calblkc.h"
#if (rba_BCL_CONFIG_Mac_WITH_CAL == 1)
#  include "rba_BCL_Mac_calmac_core.h"
#endif



/*!
 * \brief Abstract context type for CBC-MAC.
 *
 * This context type is used for all CBC-MAC flavours.
 * It is abstract, i.e., shall not be instantiated
 * directly.
 */
typedef struct rba_BCL_Mac_CbcmacCal_AbstractCtx_s
{
#if (rba_BCL_CONFIG_Mac_WITH_CAL == 1)
	const rba_BCL_Mac_Cal_Descr_st *descr_ps;
#endif /* (rba_BCL_CONFIG_Mac_WITH_CAL == 1) */

	rba_BCL_Blkc_Cal_Ctx_ut blkcCtx_u;							/*!< Context of underlying block cipher */
	size_t msgOffset_l;									/*!< Offset (in bytes) of next unoccupied
															 message byte in \a cvXorMsg_au32. */
														/* uint8 would be sufficient, but we need
														 * uint32 alignment of start and end of
														 * this struct anyway. */
	/*!
	 * \brief Combined CV and message buffer.
	 *
	 * This buffer holds both, the current chaining value
	 * (CV) and CV xor message.
	 *
	 * The first \a msgOffset_l bytes contain the buffered
	 * message bytes xor'ed to the respective CV bytes.
	 * The following bytes contain the CV only.
	 */
	uint8 cvXorMsg_au8[ rba_BCL_Blkc_Cal_MAX_BLOCK_LEN ];
} rba_BCL_Mac_CbcmacCal_AbstractCtx_st;



/*!
 * \brief CBCMAC: Maximum length of tag in bytes
 *
 * Maximum tag length in bytes, for all configured
 * block ciphers.
 */
#define rba_BCL_Mac_CbcmacCal_MAX_TAG_LEN		rba_BCL_Blkc_Cal_MAX_BLOCK_LEN

/*!
 * \brief CBCMAC: Maximum length of input blocks in bytes
 *
 * Maximum input block length in bytes, for all configured
 * block ciphers.
 */
#define rba_BCL_Mac_CbcmacCal_MAX_BLOCK_LEN		rba_BCL_Blkc_Cal_MAX_BLOCK_LEN

/*!
 * \brief CBCMAC: Maximum key length in bytes
 *
 * Maximum key length in bytes, for all configured
 * block ciphers.
 */
#define rba_BCL_Mac_CbcmacCal_MAX_KEY_LEN		rba_BCL_Blkc_Cal_MAX_KEY_LEN


#define rba_BCL_Mac_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

void rba_BCL_Mac_CbcmacCal_Start(
		rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps,
		/*@unused@*/ const size_t totalInputLen_l );


/*!
 * \brief CBC-MAC: data input function.
 *	\param[in,out] ctx_ps	Pointer to context to be used.
 *	\param[in] inputLen_l	Number of bytes to process.
 *	\param[in] input_pau8	Data to feed in, with length \a inputLen_l
 *							bytes.
 *
 * Update the already started context at \a ctx_ps
 * by feeding in \a inputLen_l bytes from buffer \a input_pau8.
 *
 * To speed up the computation, \a input_pau8 should follow the alignment
 * restrictions for #uint32 (if any) and \a inputLen_l should
 * be an integer multiple of four. Furthermore, \a inputLen_l should
 * be an integer multiple of the block length of the underlying
 * block cipher for optimal results.
 *
 * The supplied context at \a ctx_ps has to be initialised
 * by using a start function of one of the CBCMAC-based MACs
 * prior to this call.
 *
 * This function may be called multiple times before computing
 * the final message digest value using one of the CBCMAC-based
 * finish functions.
 */
extern
void rba_BCL_Mac_CbcmacCal_Update(
		rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[] );


extern
size_t rba_BCL_Mac_CbcmacCal_GetTagLen(
		const rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps );

extern
size_t rba_BCL_Mac_CbcmacCal_GetBlockLen(
		const rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps );

extern
size_t rba_BCL_Mac_CbcmacCal_GetKeyLen(
		const rba_BCL_Mac_CbcmacCal_AbstractCtx_st *ctx_ps );

#define rba_BCL_Mac_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

#if (rba_BCL_CONFIG_Mac_WITH_CAL == 1)

#if (rba_BCL_Mac_Cal_MAX_TAG_LEN < rba_BCL_Mac_CbcmacCal_MAX_TAG_LEN)
#  undef  rba_BCL_Mac_Cal_MAX_TAG_LEN
#  define rba_BCL_Mac_Cal_MAX_TAG_LEN rba_BCL_Mac_CbcmacCal_MAX_TAG_LEN
#endif

#if (rba_BCL_Mac_Cal_MAX_BLOCK_LEN < rba_BCL_Mac_CbcmacCal_MAX_BLOCK_LEN)
#  undef  rba_BCL_Mac_Cal_MAX_BLOCK_LEN
#  define rba_BCL_Mac_Cal_MAX_BLOCK_LEN rba_BCL_Mac_CbcmacCal_MAX_BLOCK_LEN
#endif

#if (rba_BCL_Mac_Cal_MAX_KEY_LEN < rba_BCL_Mac_CbcmacCal_MAX_KEY_LEN)
#  undef  rba_BCL_Mac_Cal_MAX_KEY_LEN
#  define rba_BCL_Mac_Cal_MAX_KEY_LEN rba_BCL_Mac_CbcmacCal_MAX_KEY_LEN
#endif

#endif /* (rba_BCL_CONFIG_Mac_WITH_CAL == 1) */


#endif /* RBA_BCL_MAC_CBCMACCAL_CORE_H */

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
