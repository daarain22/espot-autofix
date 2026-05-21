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
 * $Name______:rba_BCL_Nae_EcbCalv00$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************
 * $Id: EcbCalv00.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief ECB Mode of Operation using block cipher CAL.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH 
 *         <robert.szerwinski@de.bosch.com>
 *
 * Header file file for electronic code book (ECB) mode of operation, as
 * standardised in SP800-38A:2001, sect. 6.1.
 * 	- NIST. Special Publication (SP) 800-38A: Recommendation for Block Cipher
 * 	  Modes of Operation, Methods and Techniques. December 2001.
 *
 * This variant uses block cipher CAL to access the underlying block cipher.
 */
#ifndef RBA_BCL_NAE_ECBCALV00_H
#define RBA_BCL_NAE_ECBCALV00_H

#include "rba_BCL_Blkc_calblkc.h"
#include "rba_BCL_Drbg_caldrbg.h"
#if (rba_BCL_CONFIG_Nae_WITH_CAL == 1)
#  include "rba_BCL_Nae_calnae_core.h"
#endif


/************************************************************
 * Type definitions
 */

/*!
 * \brief Context type for ECB mode.
 *
 * This context type is used for the electronic code
 * book (ECB) mode of operation.
 *
 * It is for internal use only.
 */
typedef struct rba_BCL_Nae_EcbCalv00_Ctx_s
{
#if (rba_BCL_CONFIG_Nae_WITH_CAL == 1)
	const rba_BCL_Nae_Cal_Descr_st *descr_ps;
#endif /* (rba_BCL_CONFIG_Nae_WITH_CAL == 1) */
	rba_BCL_Blkc_Cal_Ctx_ut blkcCtx_u;			/*!< Block cipher state */
#if (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1)
	size_t inBufFill_l;					/*!< Number of valid bytes in inBuf */
	uint8 inBuf_au8[rba_BCL_Blkc_Cal_MAX_BLOCK_LEN];	/*!< Input buffer */
#endif /* (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1) */
	uint8 buf_au8[rba_BCL_Blkc_Cal_MAX_BLOCK_LEN];	/*!< Temporary buffer */
	rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu;		/*!< Pointer to DRBG */
	rba_BCL_Cal_Id_t paddingId;					/*!< Underlying padding method */
} rba_BCL_Nae_EcbCalv00_Ctx_st;


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief ECB mode: Maximum block length, in bytes.
 *
 * This define holds the maximum block length of this mechanism, counted in
 * bytes and over all configured underlying block ciphers.
 * To obtain the actual block length, use rba_BCL_Nae_EcbCalv00_GetBlockLen().
 */
#define rba_BCL_Nae_EcbCalv00_MAX_BLOCK_LEN	rba_BCL_Blkc_Cal_MAX_BLOCK_LEN


/*!
 * \brief ECB mode: Maximum key length, in bytes.
 *
 * This define holds the maximum key length of this mechanism, counted in
 * bytes and over all configured underlying block ciphers.
 * To obtain the actual block length, use rba_BCL_Nae_EcbCalv00_GetKeyLen().
 */
#define rba_BCL_Nae_EcbCalv00_MAX_KEY_LEN	rba_BCL_Blkc_Cal_MAX_KEY_LEN


/*!
 * \brief ECB mode: Maximum nonce length, in bytes.
 *
 * ECB mode needs no nonce at all. Thus, the maximum nonce length is zero.
 */
#define rba_BCL_Nae_EcbCalv00_MAX_NONCE_LEN	0U


/************************************************************
 * Public declarations
 */

#define rba_BCL_Nae_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
 
/*!
 * \brief ECB Mode: initialisation function.
 * 	\param[out] ctx_ps				Pointer to context to be used.
 *  \param[in] underlyingId			CAL identifier.
 *  \param[in,out] drbgCtx_pu		Pointer to DRBG context.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	If block cipher not found.
 *
 * Initialise the given context at \a ctx_ps to be used with the block cipher
 * and padding scheme as indicated by the CAL identifier given in
 * \a underlyingId.
 * This will also include any key-independent pre-processing steps.
 *
 * On encryption, some paddings schemes may require random numbers. In this
 * case, the caller shall provide an instantiated DRBG context at \a drbgCtx_pu.
 * If the context will *only* be used for decryption, or if the selected padding
 * scheme does not require any randomness, the caller may either pass a DRBG
 * instance as before, or #NULL_PTR.
 *
 *	- If initialisation was successful, returns #rba_BCL_RET_OK. The context is now
 *	  usable for any of the other function.
 *	- If one or more of the underlying primitives is not available or invalid,
 *	  return #rba_BCL_ERR_UNSUPPORTED. The context is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_EcbCalv00_Init(
		/*@out@*/ rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps,
		const rba_BCL_Cal_Id_t underlyingId,
		/*@null@*/ rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu );


/*!
 * \brief ECB Mode: setup new key.
 * 	\param[in,out] ctx_ps	Pointer to context to use.
 * 	\param[in] keyLen_l		Length of key at \a key_pau8, in bytes.
 * 	\param[in] key_pau8		Pointer to key buffer.
 * 	\return #rba_BCL_RET_OK			On success.
 *	\return #rba_BCL_ERR_KEY_LEN If \a keyLen_l too small.
 *
 * Setup a new key held in \a key_pau8 with length \a keyLen_l to be used later.
 *
 * The key length shall fit the selected underlying block cipher.
 *
 *	- If successful, returns #rba_BCL_RET_OK. The key has been setup and the caller
 *	  may proceed with rba_BCL_Nae_EcbCalv00_StartEncrypt() or
 *	  rba_BCL_Nae_EcbCalv00_StartDecrypt().
 *	- If the supplied key length does not fit the underlying block cipher,
 *	  #rba_BCL_ERR_KEY_LEN will be returned. The context remains initialised.
 *
 * The supplied context at \a ctx_ps has to initialised using
 * rba_BCL_Nae_EcbCalv00_Init() prior to this call.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_EcbCalv00_SetupKey(
		rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps,
		const size_t keyLen_l,
		const uint8 key_pau8[] );


/*!
 * \brief ECB mode encryption: start new process.
 *	\param[in,out] ctx_ps		Pointer to context to be used.
 *	\param[in] nonceLen_l		Unused.
 *	\param[in] nonce_pau8		Unused.
 *	\param[in] totalInputLen_l	Total input length in bytes. Unused.
 *	\return #rba_BCL_RET_OK				On success.
 *
 * Start the computation of a new encryption stream from an already keyed
 * context at \a ctx_ps.
 * Data may be fed in by using the rba_BCL_Nae_EcbCalv00_EncryptUpdate() function.
 * The final part of the result may be derived by using the
 * rba_BCL_Nae_EcbCalv00l_EncryptFinish() function.
 *
 * ECB mode does NOT require a nonce. Thus, \a nonceLen_l and \a nonce_pau8
 * will be ignored. The parameters are for interface compatibility only.
 *
 * ECB mode is an online mode, i.e., it does not require to know the total
 * input length before calling rba_BCL_Nae_EcbCalv00_EncryptFinish(). Thus,
 * \a totalInputLen_l will be ignored.
 *
 * The supplied context at \a ctx_ps has to be already keyed using
 * rba_BCL_Nae_EcbCalv00_SetupKey() prior to this call.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_EcbCalv00_EncryptStart(
		rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps,
		/*@unused@*/ const size_t nonceLen_l,
		/*@unused@*/ /*@null@*/ const uint8 nonce_pau8[],
		/*@unused@*/ const size_t totalInputLen_l );


/*!
 * \brief ECB mode encryption: data input function.
 *	\param[in,out] ctx_ps	Pointer to context to be used.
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
 * Update the already started context at \a ctx_ps by feeding in \a inputLen_l
 * plain text bytes of the payload from buffer \a input_pau8. The resulting
 * cipher text will be stored in \a output_pau8. The caller shall supply the
 * size of the buffer at \a output_pau8 in \a *outputLen_pl, and the function
 * will return the number of actually used bytes in the same location.
 *
 * Only multiples of the block length of the underlying mechanism are
 * supported. To process the remaining bytes, use
 * rba_BCL_Nae_EcbCalv00_EncryptFinish().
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
 * The supplied context at \a ctx_ps has to be already started for encryption
 * by using rba_BCL_Nae_EcbCalv00_EncryptStart() prior to this call.
 *
 * This function may be called multiple times before computing the final
 * output value using rba_BCL_Nae_EcbCalv00_EncryptFinish().
 */
extern
void rba_BCL_Nae_EcbCalv00_EncryptUpdate(
		rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );


/*!
 * \brief ECB mode encryption: finalise process.
 *	\param[in,out] ctx_ps		Pointer to context to be used.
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
 *	\return #rba_BCL_RET_OK				On success.
 *	\return #rba_BCL_ERR_UNSUPPORTED	On failure: need a DRBG instance.
 *	\return #rba_BCL_ERR_INPUT_LEN		On failure: \a inputLen_l invalid.
 *	\return #rba_BCL_ERR_UNSUPPORTED	The underlying mechanism required a DRBG,
 *									but it has not been supplied in the init
 *									call.
 *	\return #rba_BCL_ERR_UNSUPPORTED	The configured padding scheme is invalid
 *									or not supported.
 *	\return #rba_BCL_ERR_ENTROPY_EXHAUST	The entropy in the DRBG has been exhausted.
 *
 * Finalise the encryption process held in the context at \a ctx_ps, feeding in
 * the last chunk (strictly shorter than the block length) of plain text, and
 * outputting the last chunk of cipher text.
 * The provided output buffer shall be larger than or equal to the block length
 * of the underlying primitive.
 *
 *	- If successful, #rba_BCL_RET_OK will be returned. The context may be used for
 *	  further data streams by calling rba_BCL_Nae_EcbCalv00_EncryptStart() or
 *	  rba_BCL_Nae_EcbCalv00_DecryptStart().
 *	- If no DRBG instance has been provided in rba_BCL_Nae_EcbCalv00_Init(), but a
 *	  padding scheme requiring randomness has been selected,
 *	  #rba_BCL_ERR_UNSUPPORTED will be returned and the context is invalid.
 *	- If \a inputLen_l is not strictly smaller than the block length,
 *	  #rba_BCL_ERR_INPUT_LEN will be returned. The caller needs to repeat the call
 *	  with a valid input length.
 *	- If the underlying mechanism required a DRBG, but none has been given in
 *	  the init call, return #rba_BCL_ERR_UNSUPPORTED. The context is invalid.
 *	- If the padding scheme selected in the init call is invalid or not
 *	  supported, return #rba_BCL_ERR_UNSUPPORTED. The context is invalid.
 *	- If the entropy in the given DRBG has been exhausted, returns
 *	  #rba_BCL_ERR_ENTROPY_EXHAUST. The caller needs to reseed the DRBG and repeat
 *	  the call
 *
 * The supplied context at \a ctx_ps has to be filled with input using zero or
 * more calls to rba_BCL_Nae_EcbCalv00_EncryptUpdate() prior to this call.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_EcbCalv00_EncryptFinish(
		rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );


#if (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1)

/*!
 * \brief ECB mode decryption: start new process.
 *	\param[in,out] ctx_ps		Pointer to context to be used.
 *	\param[in] nonceLen_l		Unused.
 *	\param[in] nonce_pau8		Unused.
 *	\param[in] totalInputLen_l	Total input length in bytes. Unused.
 *	\return #rba_BCL_RET_OK				On success.
 *
 * Start the computation of a new decryption stream from an already keyed
 * context at \a ctx_ps.
 * Data may be fed in by using the rba_BCL_Nae_EcbCalv00_DecryptUpdate() function.
 * The final part of the result may be derived by using the
 * rba_BCL_Nae_EcbCalv00l_DecryptFinish() function.
 *
 * ECB mode does NOT require a nonce. Thus, \a nonceLen_l and \a nonce_pau8
 * will be ignored. The parameters are for interface compatibility only.
 *
 * ECB mode is an online mode, i.e., it does not require to know the total
 * input length before calling rba_BCL_Nae_EcbCalv00_DecryptFinish(). Thus,
 * \a totalInputLen_l will be ignored.
 *
 * The supplied context at \a ctx_ps has to be already keyed using
 * rba_BCL_Nae_EcbCalv00_SetupKey() prior to this call.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_EcbCalv00_DecryptStart(
		rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps,
		/*@unused@*/ const size_t nonceLen_l,
		/*@unused@*/ /*@null@*/ const uint8 nonce_pau8[],
		/*@unused@*/ const size_t totalInputLen_l );


/*!
 * \brief ECB mode decryption: data input function.
 *	\param[in,out] ctx_ps	Pointer to context to be used.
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
 * Update the already started context at \a ctx_ps by feeding in \a inputLen_l
 * cipher text bytes of the payload from buffer \a input_pau8. The resulting
 * plain text will be stored in \a output_pau8. The caller shall supply the size
 * of the buffer at \a output_pau8 in \a *outputLen_pl, and the function will
 * return the number of actually used bytes in the same location.
 *
 * Only multiples of the block length of the underlying mechanism are
 * supported. To process the remaining bytes, use
 * rba_BCL_Nae_EcbCalv00_DecryptFinish().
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
 * The supplied context at \a ctx_ps has to be already started for decryption
 * by using rba_BCL_Nae_EcbCalv00_DecryptStart() prior to this call.
 *
 * This function may be called multiple times before computing the final
 * output value using rba_BCL_Nae_EcbCalv00_DecryptFinish().
 */
extern
void rba_BCL_Nae_EcbCalv00_DecryptUpdate(
		rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );


/*!
 * \brief ECB mode decryption: finalise process.
 *	\param[in,out] ctx_ps		Pointer to context to be used.
 *	\param[in] inputLen_l		Number of payload bytes to process, smaller
 *								than block length. Always zero for ECB mode.
 *	\param[in] input_pau8		Payload data to feed in, with length
 *								\a inputLen_l bytes.
 *	\param[in,out] outputLen_pl IN: Pointer to available length of buffer at
 *									\a output_pau8.
 *								OUT: Pointer target will be set to number of
 *									bytes actually used at \a output_pau8.
 *	\param[out] output_pau8		Pointer to result buffer with length
 *								\a *outputLen_pl, in bytes.
 *	\return #rba_BCL_RET_OK				On success.
 *	\return #rba_BCL_ERR_INPUT_LEN	On failure: \a inputLen_l invalid.
 *
 * Finalise the decryption process held in the context at \a ctx_ps, feeding in
 * the last chunk (strictly shorter than the block length) of cipher text, and
 * outputting the last chunk of plain text. As ECB mode is non-authenticating
 * and its encryption output is always a multiple of the block length,
 * \a inputLen_l shall always be zero.
 * The provided output buffer shall be larger than or equal to the block length
 * of the underlying primitive.
 *
 *	- If successful, #rba_BCL_RET_OK will be returned. The context may be used for
 *	  further data streams by calling rba_BCL_Nae_EcbCalv00_EncryptStart() or
 *	  rba_BCL_Nae_EcbCalv00_DecryptStart().
 *	- If \a inputLen_l is not zero, return #rba_BCL_ERR_INPUT_LEN. The caller needs
 *	  to repeat the call.
 *
 * The supplied context at \a ctx_ps has to be filled with input using zero or
 * more calls to rba_BCL_Nae_EcbCalv00_DecryptUpdate() prior to this call.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_EcbCalv00_DecryptFinish(
		rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps,
		const size_t inputLen_l,
		/*@null@*/ /*@unused@*/ const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );

#endif /* (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1) */


/*!
 * \brief ECB mode: get block length.
 * 	\param[in] ctx_ps 	Pointer to context.
 * 	\return				Block length of underlying block cipher, in bytes.
 *
 * Fetch block length of underlying block cipher, in bytes.
 *
 * The supplied context at \a ctx_ps has to be initialised by calling
 * rba_BCL_Nae_EcbCalv00_Init() prior to this call.
 */
extern
size_t rba_BCL_Nae_EcbCalv00_GetBlockLen(
		const rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps );


/*!
 * \brief ECB mode: get key length.
 * 	\param[in] ctx_ps 	Pointer to context.
 * 	\return				Key length of underlying block cipher, in bytes.
 *
 * Fetch key length of underlying block cipher, in bytes.
 *
 * The supplied context at \a ctx_ps has to be initialised by calling
 * rba_BCL_Nae_EcbCalv00_Init() prior to this call.
 */
extern
size_t rba_BCL_Nae_EcbCalv00_GetKeyLen(
		const rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps );


/*!
 * \brief ECB mode: get nonce length.
 * 	\param[in] ctx_ps 	Pointer to context.
 * 	\return				Needed nonce, in bytes. Always zero.
 *
 * As ECB mode does not need a nonce, this function will always return zero and
 * is provided for interface compatibility only.
 */
extern
size_t rba_BCL_Nae_EcbCalv00_GetNonceLen(
		/*@unused@*/ const rba_BCL_Nae_EcbCalv00_Ctx_st *ctx_ps );


#define rba_BCL_Nae_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"		
		
#if (rba_BCL_CONFIG_Nae_WITH_CAL == 1)

#define rba_BCL_Nae_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"	

/*!
 * \brief CAL descriptor for ECB
 */
extern
const rba_BCL_Nae_Cal_Descr_st rba_BCL_Nae_EcbCalv00_calDescr_s;

#define rba_BCL_Nae_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"	

#if (rba_BCL_Nae_Cal_MAX_BLOCK_LEN < rba_BCL_Nae_EcbCalv00_MAX_BLOCK_LEN)
#  undef  rba_BCL_Nae_Cal_MAX_BLOCK_LEN
#  define rba_BCL_Nae_Cal_MAX_BLOCK_LEN rba_BCL_Nae_EcbCalv00_MAX_BLOCK_LEN
#endif

#if (rba_BCL_Nae_Cal_MAX_KEY_LEN < rba_BCL_Nae_EcbCalv00_MAX_KEY_LEN)
#  undef  rba_BCL_Nae_Cal_MAX_KEY_LEN
#  define rba_BCL_Nae_Cal_MAX_KEY_LEN rba_BCL_Nae_EcbCalv00_MAX_KEY_LEN
#endif

/* no nonce needed */

#endif /* (rba_BCL_CONFIG_Nae_WITH_CAL == 1) */



#endif /* RBA_BCL_NAE_ECBCALV00_H */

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
