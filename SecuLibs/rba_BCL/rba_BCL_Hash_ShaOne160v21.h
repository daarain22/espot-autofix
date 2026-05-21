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
 * $Name______:rba_BCL_Hash_ShaOne160v21$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/





















































































































































/****************************************************************
 * $Id: 136027c909d7c2b94c7ec8285f2d7fa04c2aca0f $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief ShaOne160, variant 21 hash function public header file.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@de.bosch.com>
 *
 * Public header file for the SHA-1
 * hash function.

 */
#ifndef RBA_BCL_HASH_ShaOne160v21_H
#define RBA_BCL_HASH_ShaOne160v21_H

#include "rba_BCL_Core_core.h"
#if (rba_BCL_CONFIG_Hash_WITH_CAL == 1)
#  include "rba_BCL_Hash_calhash_core.h"
#endif


/*!
 * \brief Digest length of ShaOne160v21
 *
 * Output digest length, in bytes.
 */
#define rba_BCL_Hash_ShaOne160v21_DIGEST_LEN		(160/8)


/*!
 * \brief Block length of ShaOne160v21
 *
 * Input block length, in bytes.
 */
#define rba_BCL_Hash_ShaOne160v21_BLOCK_LEN		(512/8)

/*!
 * \brief Internal state length of ShaOne160v21
 *
 * Size of the internal state that is used to
 * derive the final digest, in bytes.
 */
#define rba_BCL_Hash_ShaOne160v21_STATE_LEN		(160/8)

/*!
 * \brief Minimum padding length of ShaOne160v21
 *
 * Number of bytes that is needed at minimum to
 * correctly pad a given message at the end of
 * the hashing process, in bytes.
 *
 * Currently, all hash functions use the B512L64
 * scheme that requires one 0x80 byte, and a
 * 64 bit length field at minimum.
 */
#define rba_BCL_Hash_ShaOne160v21_MIN_PADDING_LEN		(9)



/*!
 * \brief Context type for ShaOne160v21
 *
 * Context for ShaOne160 variant 21 with
 * 160 bit digest length.
 *
 * This context shall be compatible with
 * rba_BCL_Hash_B512L64_AbstractCtx_st in the sense that all
 * fields of the abstract context are equal, except
 * for the length of the state. In particular, this means
 * that the only supported block length is 64.
 */
typedef struct rba_BCL_Hash_ShaOne160v21_Ctx_s
{
#if (rba_BCL_CONFIG_Hash_WITH_CAL == 1)
	const rba_BCL_Hash_Cal_Descr_st *descr_ps;
#endif /* (rba_BCL_CONFIG_Hash_WITH_CAL == 1) */

	/*! Number of already processed bytes
	 *  in big endian word order, host byte order.
	 *
	 *  If any overflow happens within an rba_BCL_Hash_ShaOne160v21_Update()
	 *  call, set totalLen_au32[0] to 0xffffffff
	 *  to signalise it.
	 */
	uint32 totalLen_au32[2];

	/*! Message buffer */
	uint32 msgBuf_au32[512 /32];
	/*! Internal state */
    uint32 state_au32[rba_BCL_Hash_ShaOne160v21_STATE_LEN /4];
} rba_BCL_Hash_ShaOne160v21_Ctx_st;

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"	


/*!
 * \brief ShaOne160v21: start new hash process.
 *	\param[out] ctx_ps	Pointer to context struct.
 *
 * Initialise the given ShaOne160v21 context at \a ctx_ps,
 * starting the computation of a new hash value.
 * Data may be hashed by using the rba_BCL_Hash_ShaOne160v21_Update()
 * function. The message digest value may be derived by
 * using the rba_BCL_Hash_ShaOne160v21_Finish() function.
 */
extern
void rba_BCL_Hash_ShaOne160v21_Start(
	    /*@unique@*/ /*@out@*/ rba_BCL_Hash_ShaOne160v21_Ctx_st *ctx_ps );


/*!
 * \brief ShaOne160v21 data input function.
 *	\param[in,out]	ctx_ps	Pointer to valid context struct.
 *	\param[in] inputLen_l	Number of bytes to hash.
 *	\param[in] input_pau8	Data to hash, with length \a inputLen_l
 *							bytes.
 *
 * Update the already initialised ShaOne160v21 context at \a ctx_ps
 * by hashing \a inputLen_l bytes from buffer \a input_pau8.
 * To speed up hashing, \a input_pau8 should follow the alignment
 * restrictions for #uint32 (if any) and \a inputLen_l should
 * be an integer multiple of four. Furthermore, \a inputLen_l should
 * be an integer multiple of rba_BCL_Hash_ShaOne160v21_BLOCK_LEN for optimal
 * results.
 *
 * The supplied context at \a ctx_ps has to be initialised
 * by using rba_BCL_Hash_ShaOne160v21_Start() prior to this call.
 *
 * This function may be called multiple times before computing
 * the final hash value using rba_BCL_Hash_ShaOne160v21_Finish().
 */
extern
void rba_BCL_Hash_ShaOne160v21_Update(
	    /*@unique@*/ rba_BCL_Hash_ShaOne160v21_Ctx_st *ctx_ps,
	    const size_t inputLen_l,
	    const uint8 input_pau8[] );


/*!
 * \brief ShaOne160v21 digest generation function.
 *	\param[in,out] ctx_ps		Pointer to valid context struct.
 *	\param[in] digestLen_l		Requested digest length.
 *	\param[out] digest_pau8		Buffer to store the resulting digest
 *				            	of length \a digestLen_l bytes.
 *	\return #rba_BCL_RET_OK					On success.
 *	\return #rba_BCL_ERR_INPUT_LEN		Total input length exceeded maximum.
 *	\return #rba_BCL_ERR_TAG_LEN		\a digestLen_l too small.
 *	\return #rba_BCL_ERR_INVALID		\a digestLen_l too large.
 *
 * Compute the message digest value of the context at \a ctx_ps
 * and truncate it to \a digestLen_l bytes, where
 * 1/2 * #rba_BCL_Hash_ShaOne160v21_DIGEST_LEN <= \a digestLen_l <=
 * #rba_BCL_Hash_ShaOne160v21_DIGEST_LEN.
 * I.e., the requested digest length will be checked against a
 * minimum length (configuration setting) and shall be smaller
 * than or equal to the digest length of ShaOne160,
 * rba_BCL_Hash_ShaOne160v21_DIGEST_LEN.
 *
 * The supplied context at \a ctx_ps has to be initialised
 * by using rba_BCL_Hash_ShaOne160v21_Start() or rba_BCL_Hash_ShaOne160v21_Update()
 * prior to this call.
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
 */
extern
rba_BCL_Ret_t rba_BCL_Hash_ShaOne160v21_Finish(
	    rba_BCL_Hash_ShaOne160v21_Ctx_st *ctx_ps,
	    const size_t digestLen_l,
	    /*@out@*/ uint8 digest_pau8[] );

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"	

#if (rba_BCL_CONFIG_Hash_WITH_CAL == 1)

#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief CAL descriptor for ShaOne160v21
 */
extern
const rba_BCL_Hash_Cal_Descr_st rba_BCL_Hash_ShaOne160v21_calDescr_s;

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#if (rba_BCL_Hash_Cal_MAX_DIGEST_LEN < rba_BCL_Hash_ShaOne160v21_DIGEST_LEN)
#  undef rba_BCL_Hash_Cal_MAX_DIGEST_LEN
#  define rba_BCL_Hash_Cal_MAX_DIGEST_LEN rba_BCL_Hash_ShaOne160v21_DIGEST_LEN
#endif

#if (rba_BCL_Hash_Cal_MAX_BLOCK_LEN < rba_BCL_Hash_ShaOne160v21_BLOCK_LEN)
#  undef rba_BCL_Hash_Cal_MAX_BLOCK_LEN
#  define rba_BCL_Hash_Cal_MAX_BLOCK_LEN rba_BCL_Hash_ShaOne160v21_BLOCK_LEN
#endif

#if (rba_BCL_Hash_Cal_MAX_STATE_LEN < rba_BCL_Hash_ShaOne160v21_STATE_LEN)
#  undef rba_BCL_Hash_Cal_MAX_STATE_LEN
#  define rba_BCL_Hash_Cal_MAX_STATE_LEN rba_BCL_Hash_ShaOne160v21_STATE_LEN
#endif

#endif /* (rba_BCL_CONFIG_Hash_WITH_CAL == 1) */


#endif /* RBA_BCL_HASH_ShaOne160v21_H */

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
 *   Public Header files
 *   First source code for rba_BCL
 * 
 * AR40.1.0.0; 0     21.06.2012 SW84FE
 *   Export Header to make the cryptographic libraries from COMP rba_BCL 
 *   accesible
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/