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
 * $Name______:rba_BCL_Nae_calnae$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calnae.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Cryptography abstraction layer for Non-authenticated encryption
 *        mechanisms
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * Header file containing the cryptography abstraction layer interfaces for
 * Non-Authenticated Encryption (NAE) mechanisms.
 *
 * \example nae/calnae_example.c
 *
 */
#ifndef RBA_BCL_NAE_CALNAE_H
#define RBA_BCL_NAE_CALNAE_H

#include "rba_BCL_Nae_calnae_core.h"
#if (rba_BCL_CONFIG_Nae_WITH_EcbCalv00 == 1)
#  include "rba_BCL_Nae_EcbCalv00.h"
#endif
#if (rba_BCL_CONFIG_Nae_WITH_CbcCalv00 == 1)
#  include "rba_BCL_Nae_CbcCalv00.h"
#endif
#if (rba_BCL_CONFIG_Nae_WITH_Ctr32Calv00 == 1)
#  include "rba_BCL_Nae_Ctr32Calv00.h"
#endif


/************************************************************
 * Type definitions
 */

/*!
 * \brief CAL NAE: context type.
 *
 * This union encapsulates all information necessary to use CAL for
 * non-authenticated encryption mechanisms, including the internal state of all
 * configured NAEs to ensure that the memory reserved is big enough to host the
 * context of any configured NAE mechanism.
 *
 * If CAL for NAE is enabled by configuration, all low-level context types are
 * required to be compatible, i.e., it shall be valid to cast any context into
 * a rba_BCL_Nae_Cal_Descr_st.
 */
typedef union rba_BCL_Nae_Cal_Ctx_u
{
	const rba_BCL_Nae_Cal_Descr_st	*descr_ps;
#if (rba_BCL_CONFIG_Nae_WITH_EcbCalv00 == 1)
	rba_BCL_Nae_EcbCalv00_Ctx_st		ctx_EcbCalv00_s;
#endif
#if (rba_BCL_CONFIG_Nae_WITH_CbcCalv00 == 1)
	rba_BCL_Nae_CbcCalv00_Ctx_st		ctx_CbcCalv00_s;
#endif
#if (rba_BCL_CONFIG_Nae_WITH_Ctr32Calv00 == 1)
	rba_BCL_Nae_Ctr32Calv00_Ctx_st	ctx_Ctr32Calv00_s;
#endif
} rba_BCL_Nae_Cal_Ctx_ut;



/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */

#define rba_BCL_Nae_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"
 
/*!
 * \internal
 * \brief CAL descriptor table for non-authenticated encryption mechanisms
 *
 * This is the CAL descriptor table that lists all configured (i.e. supported)
 * non-authenticated encryption mechanisms.
 *
 * For more information, see the declaration of #rba_BCL_Cal_DescrTabEntry_st.
 */
extern const
rba_BCL_Cal_DescrTabEntry_st rba_BCL_Nae_Cal_descrTable_as[];

#define rba_BCL_Nae_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#define rba_BCL_Nae_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief CAL NAE: factory call.
 * 	\param[out] ctx_pu	Pointer to context to be used.
 * 	\param[in] id					CAL identifier.
 * 	\param[in,out] drbgCtx_pu		Pointer to DRBG context.
 * 	\return #rba_BCL_RET_OK					On success.
 * 	\return #rba_BCL_ERR_UNSUPPORTED	If NAE not found.
 *
 * Use the CAL NAE factory to configure the given context at \a ctx_pu to be
 * used with the block cipher, block cipher mode and padding scheme indicated
 * by the CAL identifier given in \a id.
 * This will also include any key-independent pre-processing steps.
 *
 * Some NAE schemes may require random numbers when encrypting, e.g., for
 * padding and such.
 * In this case, the caller shall provide an instantiated DRBG context
 * at \a drbgCtx_pu. Otherwise, this parameter shall be set to #NULL_PTR.
 *
 *	- If such a NAE is not available, the return code will be
 *	  #rba_BCL_ERR_UNSUPPORTED and the operation has failed.
 *	- If the factory was successful, #rba_BCL_RET_OK will be returned and the
 *	  context may be used for further NAE operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_Cal_Factory(
		/*@out@*/ rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id,
		/*@null@*/ rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu );


/*!
 * \brief CAL NAE: factory based on descriptor table entry.
 * 	\param[out] ctx_pu	Pointer to context to be used.
 * 	\param[in] entry_ps	Pointer to descriptor table entry.
 * 	\param[in,out] drbgCtx_pu		Pointer to DRBG context.
 * 	\return #rba_BCL_RET_OK					On success.
 * 	\return #rba_BCL_ERR_UNSUPPORTED	If NAE not found.
 *
 * Use the CAL NAE factory to configure the given context at \a ctx_pu to be
 * used with the NAE indicated by given descriptor table entry at \a entry_ps.
 * This will also include any key-independent pre-processing steps.
 *
 * Some NAE schemes may require random numbers when encrypting, e.g., for
 * padding and such.
 * In this case, the caller shall provide an instantiated DRBG context
 * at \a drbgCtx_pu. Otherwise, this parameter shall be set to #NULL_PTR.
 *
 *	- If the given entry does not contain a valid NAE descriptor,
 *	  #rba_BCL_ERR_INVALID will be returned and the operation has failed
 *	  (i.e. the context remains invalid).
 *	- If the factory was successful, #rba_BCL_RET_OK will be returned and
 *	  the context may be used for further NAE operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_Cal_Factory2(
		/*@out@*/ rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps,
		/*@null@*/ rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu );


/*!
 * \brief CAL NAE: setup new key.
 * 	\param[in,out] ctx_pu	Pointer to context to use.
 * 	\param[in] keyLen_l		Length of key at \a key_pau8, in bytes.
 * 	\param[in] key_pau8		Pointer to key buffer.
 * 	\return #rba_BCL_RET_OK				On success.
 *	\return #rba_BCL_ERR_KEY_LEN	If \a keyLen_l too small.
 *
 * Setup a new key held in \a key_pau8 with length \a keyLen_l to be used later.
 *
 * The allowed key lengths may be restricted by the underlying primitive.
 * Furthermore, the key length may be checked against a minimum length
 * (configuration setting). If the provided key length does not comply with
 * these requirements, #rba_BCL_ERR_KEY_LEN will be returned and the call has
 * failed.
 *
 * The supplied context at \a ctx_pu has to configured for the use of a given
 * NAE by using any of the NAE function factories, e.g. via a
 * rba_BCL_Nae_Cal_Factory() call.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_Cal_SetupKey(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t keyLen_l,
		const uint8 key_pau8[] );


/*!
 * \brief CAL NAE encryption: start new process.
 *	\param[in,out] ctx_pu		Pointer to context to be used.
 *	\param[in] nonceLen_l		Length of nonce at \a nonce_pau8, in bytes.
 *	\param[in] nonce_pau8		Pointer to nonce buffer.
 *	\param[in] totalInputLen_l	Total input length in bytes.
 *	\return #rba_BCL_RET_OK				On success.
 *	\return #rba_BCL_ERR_INVALID	On failure: invalid inputs.
 *
 * Start the computation of a new NAE encryption process from an already keyed
 * context at \a ctx_pu.
 *
 * Data may be feed in by using the rba_BCL_Nae_Cal_EncryptUpdate() function.
 * The final part of the result may be derived by using the
 * rba_BCL_Nae_Cal_EncryptFinish() function.
 *
 * Some NAEs may not require a nonce. For these, \a nonceLen_l shall be set
 * to zero and \a nonce_pau8 to #NULL_PTR.
 *
 * Some NAEs may be offline, i.e., they require the input length at the start of
 * a stream. For these, \a totalInputLen_l shall be set to their corresponding
 * values.
 * For NAEs that are online, the given values will be ignored.
 *
 * The supplied context at \a ctx_pu has to be keyed using rba_BCL_Nae_Cal_SetupKey()
 * prior to this call.
 *
 *	- If successful, returns #rba_BCL_RET_OK.
 *	- If the nonce is invalid, e.g., has the wrong length, returns
 *	  #rba_BCL_ERR_INVALID. The call has failed and must be repeated.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_Cal_EncryptStart(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t nonceLen_l,
		const uint8 nonce_pau8[],
		const size_t totalInputLen_l );

#define rba_BCL_Nae_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"
		
/*!
 * \brief CAL NAE encryption: data input function.
 *	\param[in,out] ctx_pu	Pointer to context to be used.
 *	\param[in] inputLen_l	Number of payload bytes to process, a multiple
 *							of the block length.
 *	\param[in] input_pau8	Payload data to feed in, with length \a inputLen_l
 *							bytes.
 *	\param[in,out] outputLen_pl	IN: Pointer to available length of buffer at
 *									\a output_pau8.
 *								OUT: Pointer target will be set to number of
 *									bytes actually used at \a output_pau8.
 *	\param[out] output_pau8	Pointer to result buffer with length
 *							\a *outputLen_pl, in bytes.
 *
 * Update the already started context at \a ctx_pu by feeding in \a inputLen_l
 * bytes of the payload from buffer \a input_pau8. The result will be stored
 * in \a output_pau8. The caller shall supply the size of the buffer at
 * \a output_pau8 in \a *outputLen_pl, and the function will return the number
 * of actually used bytes in the same location.
 *
 * Only multiples of the block length of the underlying mechanism are
 * supported. To process the remaining bytes, use rba_BCL_Nae_Cal_EncryptFinish().
 *
 * To save resources in the implementation, the output buffer shall (at least)
 * be as large as the input, i.e., \a inputLen_l <= \a *outputLen_pl.
 *
 * To speed up the computation, \a input_pau8 should follow the alignment
 * restrictions for #uint32 (if any) and \a inputLen_l should
 * be an integer multiple of four. Furthermore, \a inputLen_l should
 * be an integer multiple of the block length of the underlying
 * primitive for optimal results. The same may apply to the output buffer.
 *
 * \a input_pau8 and \a output_pau8 may be aliases.
 *
 * The supplied context at \a ctx_pu has to be initialised by using
 * rba_BCL_Nae_Cal_EncryptStart() prior to this call.
 *
 * This function may be called multiple times before computing the final
 * output value using rba_BCL_Nae_Cal_EncryptFinish().
 */
LOCAL_INLINE
void rba_BCL_Nae_Cal_EncryptUpdate(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );

#define rba_BCL_Nae_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"		

/*!
 * \brief CAL NAE encryption: finalise NAE process.
 *	\param[in,out] ctx_pu		Pointer to context to be used.
 *	\param[in] inputLen_l		Number of payload bytes to process, smaller
 *								than block length.
 *	\param[in] input_pau8		Payload data to feed in, with length
 *								\a inputLen_l bytes.
 *	\param[in,out] outputLen_pl IN: Pointer to available length of buffer at
 *									\a output_pau8.
 *								OUT: Pointer target will be set to number of
 *									bytes actually used at \a output_pau8.
 *	\param[out] output_pau8		Pointer to result buffer with length
 *								\a *outputLen_pl, in bytes.
 *	\return #rba_BCL_RET_OK					On success.
 *	\return #rba_BCL_ERR_INPUT_LEN		\a inputLen_l larger than or equal to
 *									block length..
 *	\return #rba_BCL_ERR_INPUT_LEN		Total input length exceeded maximum.
 *	\return #rba_BCL_ERR_INPUT_LEN		Total input length does not match initial
 *									value and/or is invalid.
 *	\return #rba_BCL_ERR_UNSUPPORTED	The underlying mechanism required a DRBG,
 *									but it has not been supplied in the factory
 *									call.
 *	\return #rba_BCL_ERR_UNSUPPORTED	The configured padding scheme is invalid
 *									or not supported.
 *	\return #rba_BCL_ERR_ENTROPY_EXHAUST	The entropy in the DRBG has been exhausted.
 *
 * Finalise the NAE process held in the context at \a ctx_pu, feeding in the
 * last chunk of input, and outputting the last chunk of the output.
 * The provided output buffer shall be larger than or equal to the block length
 * of the underlying primitive.
 *
 * The supplied context at \a ctx_pu has to be filled with input using zero or
 * more calls to rba_BCL_Nae_Cal_EncryptUpdate() prior to this call.
 *
 *	- On success, #rba_BCL_RET_OK will be returned.
 *	- If the given input length is not smaller than the block length,
 *	  #rba_BCL_ERR_INPUT_LEN will be returned and the caller needs to repeat the
 *	  call.
 *	- If the total input length exceeds the maximum allowed for the underlying
 *	  primitive, #rba_BCL_ERR_INPUT_LEN will be returned and the context is invalid.
 *	- For offline NAEs, i.e., NAEs that need the total input length upfront, the
 *	  underlying function will compare the total length given in
 *	  rba_BCL_Nae_Cal_EncryptStart() with the actual number of input bytes. If there
 *	  is a mismatch, #rba_BCL_ERR_INPUT_LEN will be returned and the context is
 *	  invalid.
 *	- If total input length is invalid, e.g., not a multiple of the block
 *	  lengths for modes requiring it, #rba_BCL_ERR_INPUT_LEN will be returned and
 *	  the context is invalid.
 *	- If the underlying mechanism required a DRBG, but none has been given in
 *	  the factory call, return #rba_BCL_ERR_UNSUPPORTED. The context is invalid.
 *	- If the padding scheme selected in the factory is invalid or not
 *	  supported, return #rba_BCL_ERR_UNSUPPORTED. The context is invalid.
 *	- If the entropy in the given DRBG has been exhausted, returns
 *	  #rba_BCL_ERR_ENTROPY_EXHAUST. The caller needs to reseed the DRBG and repeat
 *	  the call
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_Cal_EncryptFinish(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );



#if (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1)

/*!
 * \brief CAL NAE decryption: start new NAE process.
 *	\param[in,out] ctx_pu		Pointer to context to be used.
 *	\param[in] nonceLen_l		Length of nonce at \a nonce_pau8, in bytes.
 *	\param[in] nonce_pau8		Pointer to nonce buffer.
 *	\param[in] totalInputLen_l	Total input length in bytes.
 *	\return #rba_BCL_RET_OK				On success.
 *	\return #rba_BCL_ERR_INVALID	On failure: invalid inputs.
 *
 * Start the computation of a new NAE decryption process from an already keyed
 * context at \a ctx_pu.
 * Data may be feed in by using the rba_BCL_Nae_Cal_DecryptUpdate() function.
 * The final part of the result may be derived by using the
 * rba_BCL_Nae_Cal_DecryptFinish() function.
 *
 * Some NAEs may not require a nonce. For these, \a nonceLen_l shall be set
 * to zero and \a nonce_pau8 to #NULL_PTR.
 *
 * Some NAEs may be offline, i.e., they require the total input length at the
 * start of a stream. For these, \a totalInputLen_l shall be set to its
 * corresponding value.
 * For NAEs that are online, the given value will be ignored.
 *
 * The supplied context at \a ctx_pu has to be keyed using rba_BCL_Nae_Cal_SetupKey()
 * prior to this call.
 *
 *	- If successful, returns #rba_BCL_RET_OK.
 *	- If the nonce is invalid, e.g., has the wrong length, returns
 *	  #rba_BCL_ERR_INVALID. The call has failed and must be repeated.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_Cal_DecryptStart(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t nonceLen_l,
		const uint8 nonce_pau8[],
		const size_t totalInputLen_l );

#define rba_BCL_Nae_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"		

/*!
 * \brief CAL NAE decryption: data input function.
 *	\param[in,out] ctx_pu	Pointer to context to be used.
 *	\param[in] inputLen_l	Number of payload bytes to process, a multiple
 *							of the block length.
 *	\param[in] input_pau8	Payload data to feed in, with length \a inputLen_l
 *							bytes.
 *	\param[in,out] outputLen_pl	IN: Pointer to available length of buffer at
 *									\a output_pau8.
 *								OUT: Pointer target will be set to number of
 *									bytes actually used at \a output_pau8.
 *	\param[out] output_pau8	Pointer to result buffer with length
 *							\a *outputLen_pl, in bytes.
 *
 * Update the already started context at \a ctx_pu by feeding in \a inputLen_l
 * bytes of the payload from buffer \a input_pau8. The result will be stored
 * in \a output_pau8. The caller shall supply the size of the buffer at
 * \a output_pau8 in \a *outputLen_pl, and the function will return the number
 * of actually used bytes in the same location.
 *
 * Only multiples of the block length of the underlying mechanism are
 * supported. To process the remaining bytes, use rba_BCL_Nae_Cal_DecryptFinish().
 *
 * To save resources in the implementation, the output buffer shall (at least)
 * be as large as the input, i.e., \a inputLen_l <= \a *outputLen_pl.
 *
 * To speed up the computation, \a input_pau8 should follow the alignment
 * restrictions for #uint32 (if any) and \a inputLen_l should
 * be an integer multiple of four. Furthermore, \a inputLen_l should
 * be an integer multiple of the block length of the underlying
 * primitive for optimal results. The same may apply to the output buffer.
 *
 * \a input_pau8 and \a output_pau8 may be aliases.
 *
 * The supplied context at \a ctx_pu has to be initialised by using
 * rba_BCL_Nae_Cal_DecryptStart() prior to this call.
 *
 * This function may be called multiple times before computing the final
 * output value using rba_BCL_Nae_Cal_DecryptFinish().
 */
LOCAL_INLINE
void rba_BCL_Nae_Cal_DecryptUpdate(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );

#define rba_BCL_Nae_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"		

/*!
 * \brief CAL NAE decryption: finalise NAE process.
 *	\param[in,out] ctx_pu		Pointer to context to be used.
 *	\param[in] inputLen_l		Number of payload bytes to process, smaller
 *								than block length.
 *	\param[in] input_pau8		Payload data to feed in, with length
 *								\a inputLen_l bytes.
 *	\param[in,out] outputLen_pl IN: Pointer to available length of buffer at
 *									\a output_pau8.
 *								OUT: Pointer target will be set to number of
 *									bytes actually used at \a output_pau8.
 *	\param[out] output_pau8		Pointer to result buffer with length
 *								\a *outputLen_pl, in bytes.
 *	\return #rba_BCL_RET_OK					On success.
 *	\return #rba_BCL_ERR_INPUT_LEN		\a inputLen_l larger than or equal to
 *									block length.
 *	\return #rba_BCL_ERR_INPUT_LEN		Total input length exceeded maximum.
 *	\return #rba_BCL_ERR_INPUT_LEN		Total input length does not match initial
 *									value and/or is invalid.
 *
 * Finalise the NAE decryption process held in the context at \a ctx_pu, feeding
 * in the last chunk of input, and outputting the last chunk of the output.
 * The provided input buffer shall be larger than or equal to the block length
 * of the underlying primitive.
 * The provided output buffer shall be at least as large as the input buffer.
 *
 * The supplied context at \a ctx_pu has to be initialised using
 * rba_BCL_Nae_Cal_DecryptStart(), and zero or more calls to
 * rba_BCL_Nae_Cal_DecryptUpdate() prior to this call.
 *
 *	- On success, #rba_BCL_RET_OK will be returned.
 *	- If the given input length is not smaller than the block length,
 *	  #rba_BCL_ERR_INPUT_LEN will be returned and the caller needs to repeat the
 *	  call.
 *	- If one or more of the total input length exceeds the maximum allowed for
 *	  the underlying primitive, #rba_BCL_ERR_INPUT_LEN will be returned and the
 *	  context is invalid.
 *	- For offline NAEs, i.e., NAEs that need the total length upfront, the
 *	  underlying function will compare the total length given in
 *	  rba_BCL_Nae_Cal_DecryptStart() with the actual number of input bytes. If there
 *	  is a mismatch, #rba_BCL_ERR_INPUT_LEN will be returned and the context is
 *	  invalid.
 *	- If the total input length is invalid, e.g., not a multiple of the block
 *	  lengths for modes requiring it, #rba_BCL_ERR_INPUT_LEN will be returned and
 *	  the context is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_Cal_DecryptFinish(
		rba_BCL_Nae_Cal_Ctx_ut *ctx_pu,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );


#endif /* (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1) */



/*!
 * \brief CAL NAE: get block length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Block length of underlying primitive.
 *
 * Fetch block length of underlying primitive.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given NAE by using any of the NAE function
 * factories, e.g. via a rba_BCL_Nae_Cal_Factory() call.
 */
extern
size_t rba_BCL_Nae_Cal_GetBlockLen(
		const rba_BCL_Nae_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL NAE: get key length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Key length of underlying primitive.
 *
 * Fetch key length of underlying primitive.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given NAE by using any of the NAE function
 * factories, e.g. via a rba_BCL_Nae_Cal_Factory() call.
 */
extern
size_t rba_BCL_Nae_Cal_GetKeyLen(
		const rba_BCL_Nae_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL NAE: get nonce length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Key length of underlying primitive.
 *
 * Fetch nonce length of underlying primitive.
 * If the underlying mechanism does not need a nonce, zero will be returned.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given NAE by using any of the NAE function
 * factories, e.g. via a rba_BCL_Nae_Cal_Factory() call.
 */
extern
size_t rba_BCL_Nae_Cal_GetNonceLen(
		const rba_BCL_Nae_Cal_Ctx_ut *ctx_pu );

#define rba_BCL_Nae_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"		

/************************************************************
 * Inline functions
 */
#include "rba_BCL_Nae_calnae_inl.h"


#endif /* RBA_BCL_NAE_CALNAE_H */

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
