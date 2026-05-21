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
 * $Name______:rba_BCL_Hash_B512L64$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: B512L64.h 36 2014-09-08 12:06:27Z cpoepper $
 */
/*!
 * \file
 * \brief Common parts for B512L64 family.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *	   <robert.szerwinski@de.bosch.com>
 * 
 * This header file contains the declaration of all functions
 * that are common for all hash functions that have a 512 bit
 * block length and 64 bit length tag, such as RIPEMD,
 * SHA1 and SHA2.
 */
#ifndef RBA_BCL_HASH_B512L64_H
#define RBA_BCL_HASH_B512L64_H

#include "rba_BCL_Hash_B512L64_core.h"


/************************************************************
 * Type definitions
 */


/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */

/*!
 * \brief Abstract data input function.
 *	\param[in,out]	ctx_ps	Pointer to valid context struct.
 *	\param[in] inputLen_l	Number of bytes to hash.
 *	\param[in] input_pau8	Data to hash, with length \a inputLen_l
 *							bytes.
 *	\param[in] descr_ps		Pointer to descriptor structure.
 *
 * This is an internal function, to be used by real hash functions
 * in their Update calls.
 *
 * Update the already initialised context at \a ctx_ps
 * by hashing \a inputLen_l bytes from buffer \a input_pau8.
 * To speed up hashing, \a input_pau8 should follow the alignment
 * restrictions for #uint32 (if any) and \a inputLen_l should
 * be an integer multiple of four. Furthermore, \a inputLen_l should
 * be an integer multiple of the block length, 64, for optimal
 * results.
 *
 * The supplied context at \a ctx_ps has to be initialised
 * by using rba_BCL_Hash_*Start() prior to this call.
 *
 * This function may be called multiple times before computing
 * the final hash value using rba_BCL_Hash_B512L64_Finish().
 *
 * \a descr_ps shall be a pointer to the descriptor struct.
 */
extern
void rba_BCL_Hash_B512L64_Update(
		rba_BCL_Hash_B512L64_AbstractCtx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		const rba_BCL_Hash_B512L64_Descr_st *descr_ps );


/*!
 * \brief Abstract digest generation function.
 *	\param[in,out] ctx_ps		Pointer to valid context struct.
 *	\param[in] digestLen_l		Requested digest length.
 *	\param[out] digest_pau8		Buffer to store the resulting digest
 *				            	of length \a digestLen_l bytes.
 *	\param[in] descr_ps			Pointer to descriptor structure.
 *	\param[in] state_pau32		Pointer to hash function state.
 *								This is required as the abstract context
 *								type does not cover it.
 *	\return #rba_BCL_RET_OK				On success.
 *	\return #rba_BCL_ERR_INPUT_LEN	Total input length exceeded maximum.
 *	\return #rba_BCL_ERR_TAG_LEN	Requested digest length too small.
 *	\return #rba_BCL_ERR_INVALID	Requested digest length too big.
 *
 * This is an internal function, to be used by real hash functions
 * in their Finish calls.
 *
 * Compute the message digest value of the context at \a ctx_ps
 * and truncate it to \a digestLen_l bytes, where
 * 0 <= \a digestLen_l <= rba_BCL_Hash_*DIGEST_LEN. I.e., the requested
 * digest length shall be smaller than or equal to the digest length of the
 * actual hash function.
 *
 * The supplied context at \a ctx_ps has to be initialised by using
 * rba_BCL_Hash_*Start() or rba_BCL_Hash_*Update() prior to this call.
 *
 *  - If the total input length exceeds the maximum allowed for the underlying
 *    hash function, #rba_BCL_ERR_INPUT_LEN will be returned and the context is
 *    invalid.
 *  - If the requested digest length is bigger than the digest length of the
 *    underlying hash function, #rba_BCL_ERR_INVALID will be returned. The context
 *    remains valid, however, the buffer \a digest_pau8 remains invalid.
 *  - If the requested digest length is smaller than the (configurable) minimum
 *    length, #rba_BCL_ERR_TAG_LEN will be returned. This is typically half the
 *    digest length of the underlying hash function.
 *    The context remains valid, and the buffer at \a digest_pau8 *will* be
 *    filled with the requested digest. Thus, a caller may ignore this error
 *    code when taking into account that the digest length did not fullfill
 *    the minimum length checks.
 *  - On success, #rba_BCL_RET_OK will be returned.
 *
 * \a descr_ps shall be a pointer to the descriptor struct.
 */
extern
rba_BCL_Ret_t rba_BCL_Hash_B512L64_Finish(
	/*@unique@*/ rba_BCL_Hash_B512L64_AbstractCtx_st *ctx_ps,
	const size_t digestLen_l,
	/*@out@*/ uint8 digest_pau8[],
	const rba_BCL_Hash_B512L64_Descr_st *descr_ps,
	const uint32 state_pau32[] );



#endif /* RBA_BCL_HASH_B512L64_H */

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
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/