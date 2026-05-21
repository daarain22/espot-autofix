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
 * $Name______:rba_BCL_Hash_calhash$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calhash.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Cryptography abstraction layer for hash functions.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the cryptography abstraction
 * layer interfaces for hash functions.
 *
 * \example hash/calhash_example.c
 */
#ifndef RBA_BCL_HASH_CALHASH_H
#define RBA_BCL_HASH_CALHASH_H

#include "rba_BCL_Hash_calhash_core.h"

#if (rba_BCL_CONFIG_Hash_WITH_Ripemd128v00 == 1)
#  include "rba_BCL_Hash_Ripemd128v00.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd128v10 == 1)
#  include "rba_BCL_Hash_Ripemd128v10.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd128v20 == 1)
#  include "rba_BCL_Hash_Ripemd128v20.h"
#endif

#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v00 == 1)
#  include "rba_BCL_Hash_Ripemd160v00.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v10 == 1)
#  include "rba_BCL_Hash_Ripemd160v10.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v20 == 1)
#  include "rba_BCL_Hash_Ripemd160v20.h"
#endif

#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v00 == 1)
#  include "rba_BCL_Hash_ShaOne160v00.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v01 == 1)
#  include "rba_BCL_Hash_ShaOne160v01.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v10 == 1)
#  include "rba_BCL_Hash_ShaOne160v10.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v11 == 1)
#  include "rba_BCL_Hash_ShaOne160v11.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v20 == 1)
#  include "rba_BCL_Hash_ShaOne160v20.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v21 == 1)
#  include "rba_BCL_Hash_ShaOne160v21.h"
#endif

#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v00 == 1)
#  include "rba_BCL_Hash_ShaTwo224v00.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v01 == 1)
#  include "rba_BCL_Hash_ShaTwo224v01.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v10 == 1)
#  include "rba_BCL_Hash_ShaTwo224v10.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v11 == 1)
#  include "rba_BCL_Hash_ShaTwo224v11.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v20 == 1)
#  include "rba_BCL_Hash_ShaTwo224v20.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 == 1)
#  include "rba_BCL_Hash_ShaTwo224v21.h"
#endif

#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v00 == 1)
#  include "rba_BCL_Hash_ShaTwo256v00.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v01 == 1)
#  include "rba_BCL_Hash_ShaTwo256v01.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v10 == 1)
#  include "rba_BCL_Hash_ShaTwo256v10.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v11 == 1)
#  include "rba_BCL_Hash_ShaTwo256v11.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v20 == 1)
#  include "rba_BCL_Hash_ShaTwo256v20.h"
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)
#  include "rba_BCL_Hash_ShaTwo256v21.h"
#endif


/************************************************************
 * Type definitions
 */

/*!
 * \brief CAL hash functions: context type.
 *
 * This union encapsulates all information necessary
 * to use CAL for hash functions, including the internal
 * state of all configured hash functions to
 * ensure that the memory reserved is big enough
 * to host the context of any configured hash function.
 *
 * If CAL for hash functions is enabled by configuration,
 * all low-level context types are required to be
 * compatible, i.e., it shall be valid to cast any
 * context into a rba_BCL_Hash_Cal_Descr_st.
 */
typedef union rba_BCL_Hash_Cal_Ctx_u
{
	const rba_BCL_Hash_Cal_Descr_st		*descr_ps;

#if (rba_BCL_CONFIG_Hash_WITH_Ripemd128v00 == 1)
	rba_BCL_Hash_Ripemd128v00_Ctx_st	ctx_Ripemd128v00_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd128v10 == 1)
	rba_BCL_Hash_Ripemd128v10_Ctx_st	ctx_Ripemd128v10_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd128v20 == 1)
	rba_BCL_Hash_Ripemd128v20_Ctx_st	ctx_Ripemd128v20_s;
#endif

#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v00 == 1)
	rba_BCL_Hash_Ripemd160v00_Ctx_st	ctx_Ripemd160v00_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v10 == 1)
	rba_BCL_Hash_Ripemd160v10_Ctx_st	ctx_Ripemd160v10_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v20 == 1)
	rba_BCL_Hash_Ripemd160v20_Ctx_st	ctx_Ripemd160v20_s;
#endif

#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v00 == 1)
	rba_BCL_Hash_ShaOne160v00_Ctx_st	ctx_ShaOne160v00_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v01 == 1)
	rba_BCL_Hash_ShaOne160v01_Ctx_st	ctx_ShaOne160v01_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v10 == 1)
	rba_BCL_Hash_ShaOne160v10_Ctx_st	ctx_ShaOne160v10_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v11 == 1)
	rba_BCL_Hash_ShaOne160v11_Ctx_st	ctx_ShaOne160v11_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v20 == 1)
	rba_BCL_Hash_ShaOne160v20_Ctx_st	ctx_ShaOne160v20_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v21 == 1)
	rba_BCL_Hash_ShaOne160v21_Ctx_st	ctx_ShaOne160v21_s;
#endif

#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v00 == 1)
	rba_BCL_Hash_ShaTwo224v00_Ctx_st	ctx_ShaTwo224v00_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v01 == 1)
	rba_BCL_Hash_ShaTwo224v01_Ctx_st	ctx_ShaTwo224v01_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v10 == 1)
	rba_BCL_Hash_ShaTwo224v10_Ctx_st	ctx_ShaTwo224v10_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v11 == 1)
	rba_BCL_Hash_ShaTwo224v11_Ctx_st	ctx_ShaTwo224v11_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v20 == 1)
	rba_BCL_Hash_ShaTwo224v20_Ctx_st	ctx_ShaTwo224v20_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 == 1)
	rba_BCL_Hash_ShaTwo224v21_Ctx_st	ctx_ShaTwo224v21_s;
#endif

#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v00 == 1)
	rba_BCL_Hash_ShaTwo256v00_Ctx_st	ctx_ShaTwo256v00_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v01 == 1)
	rba_BCL_Hash_ShaTwo256v01_Ctx_st	ctx_ShaTwo256v01_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v10 == 1)
	rba_BCL_Hash_ShaTwo256v10_Ctx_st	ctx_ShaTwo256v10_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v11 == 1)
	rba_BCL_Hash_ShaTwo256v11_Ctx_st	ctx_ShaTwo256v11_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v20 == 1)
	rba_BCL_Hash_ShaTwo256v20_Ctx_st	ctx_ShaTwo256v20_s;
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)
	rba_BCL_Hash_ShaTwo256v21_Ctx_st	ctx_ShaTwo256v21_s;
#endif

} rba_BCL_Hash_Cal_Ctx_ut;



/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */
 
#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

/*!
 * \internal
 * \brief CAL descriptor table for hash functions.
 *
 * This is the CAL descriptor table that lists
 * all configured (i.e. supported) hash functions.
 *
 * For more information, see #rba_BCL_Cal_DescrTabEntry_st.
 */
extern
const rba_BCL_Cal_DescrTabEntry_st rba_BCL_Hash_Cal_descrTable_as[];

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief CAL hash functions: factory call.
 *  \param[out] ctx_pu	Pointer to context to be used.
 *  \param[in] id		CAL identifier.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	If hash function not found.
 *
 * Use the CAL hash function factory to configure
 * the given context at \a ctx_pu to be used with
 * the hash function indicated by the CAL identifier
 * given in \a id.
 *
 * If such a hash function is not available, the return code
 * will be #rba_BCL_ERR_UNSUPPORTED and the operation has
 * failed.
 * If the factory was successful, #rba_BCL_RET_OK will be
 * returned and the context may be used for further
 * hash function operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Hash_Cal_Factory(
		/*@out@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id );

/*!
 * \brief CAL hash functions: factory based on descriptor table entry.
 *  \param[out] ctx_pu				Pointer to context to be used.
 *  \param[in] entry_ps				Pointer to descriptor table entry.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	If hash function not found.
 *
 * Use the CAL hash function factory to configure
 * the given context at \a ctx_pu to be used with
 * the hash function indicated by given descriptor
 * table entry at \a entry_ps.
 *
 * If the given entry does not contain a valid hash function
 * descriptor, #rba_BCL_ERR_UNSUPPORTED will be returned
 * and the operation has failed (i.e. the context remains
 * invalid).
 * If the factory was successful, #rba_BCL_RET_OK will be
 * returned and the context may be used for further
 * hash function operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Hash_Cal_Factory2(
		/*@out@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps );


/*!
 * \brief CAL hash: data input function.
 *	\param[in,out] ctx_pu	Pointer to context to be used.
 *	\param[in] inputLen_l	Number of bytes to hash.
 *	\param[in] input_pau8	Data to hash, with length \a inputLen_l
 *							bytes.
 *
 * Update the already initialised context at \a ctx_pu
 * by hashing \a inputLen_l bytes from buffer \a input_pau8.
 *
 * To speed up hashing, \a input_pau8 should follow the alignment
 * restrictions for #uint32 (if any) and \a inputLen_l should
 * be an integer multiple of four. Furthermore, \a inputLen_l should
 * be an integer multiple of rba_BCL_Hash_Ripemd160v00_BLOCK_LEN for optimal
 * results.
 *
 * The supplied context at \a ctx_pu has to be initialised
 * by using rba_BCL_Hash_Cal_Start() prior to this call.
 *
 * This function may be called multiple times before computing
 * the final hash value using rba_BCL_Hash_Cal_Finish().
 */
extern
void rba_BCL_Hash_Cal_Update(
		/*@unique@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu,
		const size_t inputLen_l,
		const uint8 input_pau8[] );

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"
		
/*!
 * \brief CAL hash: start new hash process.
 *	\param[in,out] ctx_pu	Pointer to context to be used.
 *
 * Initialise the given CAL hash context at \a ctx_pu,
 * starting the computation of a new hash value.
 * Data may be hashed by using the rba_BCL_Hash_Cal_Update()
 * function. The message digest value may be derived by
 * using the rba_BCL_Hash_Cal_Finish() function.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given hash function by using any of the
 * hash function factories, e.g. via a rba_BCL_Hash_Cal_Factory()
 * call.
 */
LOCAL_INLINE
void rba_BCL_Hash_Cal_Start(
		/*@unique@*/ /*@out@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu );
		
		
/*!
 * \brief CAL hash: digest generation function.
 *	\param[in,out] ctx_pu		Pointer to context to be used.
 *	\param[in] digestLen_l		Requested digest length.
 *	\param[out] digest_pau8		Buffer to store the resulting digest
 *				            	of length digestLen_l bytes.
 *	\return #rba_BCL_RET_OK					On success.
 *	\return #rba_BCL_ERR_INPUT_LEN		Total input length exceeded maximum.
 *	\return #rba_BCL_ERR_TAG_LEN		\a digestLen_l too small.
 *	\return #rba_BCL_ERR_INVALID		\a digestLen_l too large.
 *
 * Compute the message digest value of the context at \a ctx_pu
 * and truncate it to \a digestLen_l bytes, where
 * 1/2 * rba_BCL_Hash_Cal_GetDigestLen() <= \a digestLen_l <=
 * rba_BCL_Hash_Cal_GetDigestLen().
 * I.e., the requested digest length will be checked against a
 * minimum length (configuration setting) and shall be smaller
 * than or equal to the digest length of the underlying hash
 * function.
 *
 * The supplied context at \a ctx_pu has to be initialised
 * by using rba_BCL_Hash_Cal_Start() or rba_BCL_Hash_Cal_Update()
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
LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Hash_Cal_Finish(
		/*@unique@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu,
		const size_t digestLen_l,
		/*@out@*/ uint8 digest_pau8[] );

		
#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"		

/*!
 * \brief CAL hash function: get digest length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Digest length of underlying primitive.
 *
 * Fetch digest length of underlying primitive.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given hash function by using any of the
 * hash function factories, e.g. via a rba_BCL_Hash_Cal_Factory(),
 * prior to this call.
 */
extern
size_t rba_BCL_Hash_Cal_GetDigestLen(
		const rba_BCL_Hash_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL hash function: get block length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Block length of underlying primitive.
 *
 * Fetch block length of underlying primitive.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given hash function by using any of the
 * hash function factories, e.g. via a rba_BCL_Hash_Cal_Factory(),
 * prior to this call.
 */
extern
size_t rba_BCL_Hash_Cal_GetBlockLen(
		const rba_BCL_Hash_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL hash function: get state length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				State length of underlying primitive.
 *
 * Fetch internal state length of underlying primitive.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given hash function by using any of the
 * hash function factories, e.g. via a rba_BCL_Hash_Cal_Factory(),
 * prior to this call.
 */
extern
size_t rba_BCL_Hash_Cal_GetStateLen(
		const rba_BCL_Hash_Cal_Ctx_ut *ctx_pu );

/*!
 * \brief CAL hash function: get minimum padding length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Min. padding length of underlying primitive.
 *
 * Fetch minimum length of applied padding scheme.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given hash function by using any of the
 * hash function factories, e.g. via a rba_BCL_Hash_Cal_Factory(),
 * prior to this call.
 */
extern
size_t rba_BCL_Hash_Cal_GetMinPaddingLen(
		const rba_BCL_Hash_Cal_Ctx_ut *ctx_pu );

#define rba_BCL_Hash_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"	

/************************************************************
 * Inline functions
 */
#include "rba_BCL_Hash_calhash_inl.h"


#endif /* RBA_BCL_HASH_CALHASH_H */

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
 *   adapted file generated with new rba_BCL generator version
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   Public Header files
 *   First source code for rba_BCL
 * 
 * AR40.2.0.0; 0     07.11.2012 SW84FE
 *   .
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