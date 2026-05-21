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
 * $Name______:rba_BCL_Mac_CmacCalv00$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/




















































































































/****************************************************************
 * $Id: 1f54c3290e7c815ddf62f8413a30b570e89d9d3f $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief CMAC, using the block cipher CAL.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *	   <robert.szerwinski@de.bosch.com>
 *
 * Header file for NIST's CMAC, as defined in
 * 		"SP800-38B: The CMAC mode for Authentication.",
 * 		National Institute of Standards and Technology, 2005.
 * This is equivalent to OMAC1. For the original OMAC as in
 * 		"OMAC: One-Key CBC MAC", Iwata and Kurosawa, 2003.
 * see the OMAC implementation.
 *
 * This variant of CMAC uses block cipher primitives via the
 * abstract interface (CAL).
 */

















#ifndef RBA_BCL_MAC_CmacCalv00_H
#define RBA_BCL_MAC_CmacCalv00_H

#include "rba_BCL_Mac_CbcmacCal_core.h"


/*!
 * \brief Context type for CMAC.
 *
 * This context type is used for CMAC.
 */
typedef struct rba_BCL_Mac_CmacCalv00_Ctx_s
{
	rba_BCL_Mac_CbcmacCal_AbstractCtx_st cbcmacCtx_s;		/*!< Abstract CBCMAC context, must be first */
    uint8 k1_au8[ rba_BCL_Blkc_Cal_MAX_BLOCK_LEN ];	/*!< Sub-key K1 */
    uint8 k2_au8[ rba_BCL_Blkc_Cal_MAX_BLOCK_LEN ];	/*!< Sub-key K2 */
} rba_BCL_Mac_CmacCalv00_Ctx_st;


/*!
 * \brief CmacCalv00: Maximum length of tag in bytes
 *
 * Maximum tag length in bytes, for all configured
 * block ciphers.
 */
#define rba_BCL_Mac_CmacCalv00_MAX_TAG_LEN		rba_BCL_Mac_CbcmacCal_MAX_TAG_LEN

/*!
 * \brief CmacCalv00: Maximum length of input blocks in bytes
 *
 * Maximum input block length in bytes, for all configured
 * block ciphers.
 */
#define rba_BCL_Mac_CmacCalv00_MAX_BLOCK_LEN	rba_BCL_Mac_CbcmacCal_MAX_BLOCK_LEN

/*!
 * \brief CmacCalv00: Maximum key length in bytes
 *
 * Maximum key length in bytes, for all configured
 * block ciphers. Use rba_BCL_Mac_CmacCalv00_GetKeyLen()
 * to obtain the correct value for the selected block cipher
 * once rba_BCL_Mac_CmacCalv00_Init() has been completed successfully.
 */
#define rba_BCL_Mac_CmacCalv00_MAX_KEY_LEN		rba_BCL_Mac_CbcmacCal_MAX_KEY_LEN


/************************************************************
 * Public declarations
 */
 
#define rba_BCL_Mac_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

/*!
 * \brief CmacCalv00: Initialisation function.
 * 	\param[out] ctx_ps	Pointer to context to be used.
 *  \param[in] blkcId			CAL identifier of underlying block cipher.
 *  \return #rba_BCL_RET_OK				On success.
 *  \return #rba_BCL_ERR_INVALID	If block cipher not found.
 *  \return #rba_BCL_ERR_INVALID	If the block length of the block cipher
 *  							is not supported.
 *
 * Initialise the context given at \a ctx_ps to be used for
 * CMAC using the block cipher specified by the CAL identifier
 * \a blkcId.
 *
 * If such a block cipher is not available, the return code will be
 * #rba_BCL_ERR_INVALID and the operation has failed.
 * If such a block cipher is available, but this implementation of
 * CMAC does not support its block size, #rba_BCL_ERR_INVALID will be
 * returned and the operation has failed.
 * If the call was successful, #rba_BCL_RET_OK will be returned and the
 * context may be used for further MAC operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Mac_CmacCalv00_Init(
		rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
		const rba_BCL_Cal_Id_t blkcId );


/*!
 * \brief CmacCalv00: setup new key.
 * 	\param[in,out] ctx_ps	Pointer to context to be used.
 * 	\param[in] keyLen_l		Length of key at \a key_pau8, in bytes.
 * 	\param[in] key_pau8		Pointer to key buffer.
 * 	\return #rba_BCL_RET_OK				On success.
 *	\return #rba_BCL_ERR_KEY_LEN	If \a keyLen_l is invalid.
 *
 * Setup a new key held in \a key_pau8 with length \a keyLen_l
 * to be used with later data streams.
 *
 * The key length must be exactly the key length of the
 * underlying block cipher. If this is not the case,
 * #rba_BCL_ERR_KEY_LEN will be returned and the call has failed.
 * If the call was successful, #rba_BCL_RET_OK will be returned.
 *
 * The supplied context at \a ctx_ps has to be initialised
 * using rba_BCL_Mac_CmacCalv00_Init() prior to this call.
 */
extern
rba_BCL_Ret_t rba_BCL_Mac_CmacCalv00_SetupKey(
		rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
		const size_t keyLen_l,
		const uint8 key_pau8[] );

#define rba_BCL_Mac_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
		
/*!
 * \brief CmacCalv00: start new MAC process.
 *	\param[in,out] ctx_ps		Pointer to context to be used.
 *	\param[in] totalInputLen_l	Not needed. Ignored.
 *
 * Start the computation of a new message authentication
 * tag from an already keyed context at \a ctx_ps.
 * Data may be feed in by using the rba_BCL_Mac_CmacCalv00_Update()
 * function. The message digest value may be derived by
 * using the rba_BCL_Mac_CmacCalv00_Finish() function.
 *
 * CMAC is an online MAC. Thus, \a totalInputLen_l will
 * be ignored.
 *
 * The supplied context at \a ctx_ps has to be already keyed
 * using a rba_BCL_Mac_CmacCalv00_SetupKey() call.
 */
LOCAL_INLINE
void rba_BCL_Mac_CmacCalv00_Start(
		rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
		/*@unused@*/ const size_t totalInputLen_l );


/*!
 * \brief CmacCalv00: data input function.
 *	\param[in,out] ctx_ps	Pointer to context to be used.
 *	\param[in] inputLen_l	Number of bytes to hash.
 *	\param[in] input_pau8	Data to feed in, with length \a inputLen_l
 *							bytes.
 *
 * Update the already started context at \a ctx_ps by feeding in
 * \a inputLen_l bytes from buffer \a input_pau8.
 *
 * To speed up the computation, \a input_pau8 should follow the alignment
 * restrictions for #uint32 (if any) and \a inputLen_l should
 * be an integer multiple of four. Furthermore, \a inputLen_l should
 * be an integer multiple of the block length of the underlying
 * block cipher for optimal results.
 * This value may be obtained using rba_BCL_Mac_CmacCalv00_GetBlockLen().
 *
 * The supplied context at \a ctx_ps has to be initialised
 * by using rba_BCL_Mac_CmacCalv00_Start() prior to this call.
 *
 * This function may be called multiple times before computing
 * (or verifying) the final message digest value using
 * rba_BCL_Mac_CmacCalv00_Finish().
 */
LOCAL_INLINE
void rba_BCL_Mac_CmacCalv00_Update(
	    rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
	    const size_t inputLen_l,
	    const uint8 input_pau8[] );

		
#define rba_BCL_Mac_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 		

/*!
 * \brief CmacCalv00: tag generation/verification function.
 *	\param[in,out] ctx_ps		Pointer to context to be used.
 *	\param[in] tagLen_l			Length of the buffer at \a tag_pau8 in bytes.
 *	\param[out] tag_pau8		Iff \a generateNotVerify_b is #TRUE: Pointer to the
 *								buffer to store the resulting MAC tag of length
 *								\a tagLen_l bytes.
 *	\param[in] tag_pau8			Iff \a generateNotVerify_b is #FALSE: Pointer to the
 *								buffer that holds the reference MAC tag of length
 *								\a tagLen_l bytes.
 *	\param[in] generateNotVerify_b	If #TRUE, generate MAC tag and output to \a tag_pau8.
 *									If #FALSE, verify the MAC tag provided in \a tag_pau8.
 *	\return #rba_BCL_RET_OK					On success.
 *	\return #rba_BCL_ERR_INPUT_LEN	Total input length exceeded maximum.
 *	\return #rba_BCL_ERR_TAG_LEN		\a tagLen_l too small.
 *	\return #rba_BCL_ERR_INVALID		\a tagLen_l too large.
 *	\return #rba_BCL_ERR_VERIFICATION_FAIL	(Possible only iff \a generateNotVerify_b is #FALSE):
 *										MAC tag verification failed. Thus, the message has
 *										been altered.
 *
 * Compute the message digest value of the context at \a ctx_ps
 * and truncate it to \a tagLen_l bytes. If \a generateNotVerify_b is
 * set to #TRUE, output the MAC tag into \a tag_pau8. If \a generateNotVerify_b
 * is set to #FALSE, use the provided MAC tag reference to perform MAC
 * verification.
 *
 * The supplied context at \a ctx_ps has to be initialised using
 * rba_BCL_Mac_CmacCalv00_Start() or rba_BCL_Mac_CmacCalv00_Update() prior to this call.
 *
 * If the total input length exceeds the maximum allowed for
 * the underlying primitive, #rba_BCL_ERR_INPUT_LEN will be
 * returned and the context is invalid.
 * If \a tagLen_l is too small, #rba_BCL_ERR_TAG_LEN will be
 * returned and the call failed.
 * If \a tagLen_l is too large, #rba_BCL_ERR_INVALID will be
 * returned and the call failed.
 * On success, #rba_BCL_RET_OK will be returned.
 */
extern
rba_BCL_Ret_t rba_BCL_Mac_CmacCalv00_Finish(
	    rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
	    const size_t tagLen_l,
	    uint8 tag_pau8[],
	    const boolean generateNotVerify_b );


#define rba_BCL_Mac_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 		
		
/*!
 * \brief CmacCalv00: get maximum tag length.
 * 	\param[in] ctx_ps 	Pointer to context.
 * 	\return				Maximum tag length in bytes.
 *
 * Fetch maximum tag length. For CMAC, this will depend on
 * the selected underlying block cipher. As truncation is supported,
 * smaller tag lengths can also be requested in rba_BCL_Mac_CmacCalv00_Finish(),
 * provided they fulfil minimum length checks (if configured).
 *
 * The supplied context at \a ctx_ps has to be initialised
 * using rba_BCL_Mac_CmacCalv00_Init() prior to this call.
 */
LOCAL_INLINE
size_t rba_BCL_Mac_CmacCalv00_GetTagLen(
	    const rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps );

/*!
 * \brief CmacCalv00: get block length.
 * 	\param[in] ctx_ps 	Pointer to context.
 * 	\return				Input block length in bytes.
 *
 * Fetch block length. This can be used in rba_BCL_Mac_CmacCalv00_Update()
 * calls to speed up computation. For CMAC, this translates
 * to the input block length of the underlying block cipher.
 *
 * The supplied context at \a ctx_ps has to be initialised
 * using rba_BCL_Mac_CmacCalv00_Init() prior to this call.
 */
LOCAL_INLINE
size_t rba_BCL_Mac_CmacCalv00_GetBlockLen(
	    const rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps );

/*!
 * \brief CmacCalv00: get key length.
 * 	\param[in] ctx_ps 	Pointer to context.
 * 	\return				Maximum key length in bytes.
 *
 * Fetch key length. For CMAC, this will be the key length
 * of the underlying block cipher.
 *
 * The supplied context at \a ctx_ps has to be initialised
 * using rba_BCL_Mac_CmacCalv00_Init() prior to this call.
 */
LOCAL_INLINE
size_t rba_BCL_Mac_CmacCalv00_GetKeyLen(
	    const rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps );



#if (rba_BCL_CONFIG_Mac_WITH_CAL == 1)

#define rba_BCL_Mac_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

/*!
 * \brief CAL descriptor for CmacCalv00
 *
 * This is the CAL MAC descriptor for CmacCalv00.
 * As CmacCalv00 is based on CAL blkc, the source
 * behind this descriptor will be able to support
 * all configured block ciphers.
 */
extern const
rba_BCL_Mac_Cal_Descr_st rba_BCL_Mac_CmacCalv00_calDescr_s;

/* no update of rba_BCL_Mac_Cal_MAX_* necessary- already done in CbcmalCal header. */

#define rba_BCL_Mac_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#endif /* (rba_BCL_CONFIG_Mac_WITH_CAL == 1) */



/*** inline functions ***/
#include "rba_BCL_Mac_CmacCalv00_inl.h"




#endif /* RBA_BCL_MAC_CmacCalv00_H */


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
