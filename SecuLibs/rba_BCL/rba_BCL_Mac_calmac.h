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
 * $Name______:rba_BCL_Mac_calmac$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calmac.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Cryptography abstraction layer for MACs.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the cryptography abstraction
 * layer interfaces for message authentication codes (MACs).
 *
 * \example mac/calmac_example.c
 */
#ifndef RBA_BCL_MAC_CALMAC_H
#define RBA_BCL_MAC_CALMAC_H

#include "rba_BCL_Mac_calmac_core.h"

#if (rba_BCL_CONFIG_Mac_WITH_HmacCalv00 == 1)
#  include "rba_BCL_Mac_HmacCalv00.h"
#endif
#if (rba_BCL_CONFIG_Mac_WITH_CmacCalv00 == 1)
#  include "rba_BCL_Mac_CmacCalv00.h"
#endif
#if (rba_BCL_CONFIG_Mac_WITH_OmacCalv00 == 1)
#  include "rba_BCL_Mac_OmacCalv00.h"
#endif


/************************************************************
 * Type definitions
 */

/*!
 * \brief CAL MAC: context type.
 *
 * This union encapsulates all information necessary
 * to use CAL for MACs, including the internal state of all
 * configured MACs to ensure that the memory reserved is
 * big enough to host the context of any configured MAC.
 *
 * If CAL for MACs is enabled by configuration, all low-level
 * context types are required to be compatible, i.e., it
 * shall be valid to cast any context into a rba_BCL_Mac_Cal_Descr_st.
 */
typedef union rba_BCL_Mac_Cal_Ctx_u
{
	const rba_BCL_Mac_Cal_Descr_st		*descr_ps;

#if (rba_BCL_CONFIG_Mac_WITH_HmacCalv00 == 1)
	rba_BCL_Mac_HmacCalv00_Ctx_st	ctx_HmacCalv00_s;
#endif
#if (rba_BCL_CONFIG_Mac_WITH_CmacCalv00 == 1)
	rba_BCL_Mac_CmacCalv00_Ctx_st	ctx_CmacCalv00_s;
#endif
#if (rba_BCL_CONFIG_Mac_WITH_OmacCalv00 == 1)
	rba_BCL_Mac_OmacCalv00_Ctx_st	ctx_OmacCalv00_s;
#endif
} rba_BCL_Mac_Cal_Ctx_ut;



/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */
 
#define rba_BCL_Mac_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

/*!
 * \internal
 * \brief CAL descriptor table for MACs.
 *
 * This is the CAL descriptor table that lists
 * all configured (i.e. supported) MACs.
 *
 * For more information see #rba_BCL_Cal_DescrTabEntry_st.
 */
extern
const rba_BCL_Cal_DescrTabEntry_st rba_BCL_Mac_Cal_descrTable_as[];

#define rba_BCL_Mac_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#define rba_BCL_Mac_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief CAL MAC: factory call.
 * 	\param[out] ctx_pu	Pointer to context to be used.
 *  \param[in] id		CAL identifier.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	If MAC not found.
 *
 * Use the CAL MAC factory to configure the given context
 * at \a ctx_pu to be used with the MAC indicated by the CAL
 * identifier given in \a id.
 *
 * If such a MAC is not available, the return code will be
 * #rba_BCL_ERR_UNSUPPORTED and the operation has failed.
 * If the factory was successful, #rba_BCL_RET_OK will be
 * returned and the context may be used for further
 * MAC operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Mac_Cal_Factory(
		/*@out@*/ rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id );

/*!
 * \brief CAL MAC: factory based on descriptor table entry.
 * 	\param[out] ctx_pu				Pointer to context to be used.
 *  \param[in] entry_ps				Pointer to descriptor table entry.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	If MAC not found.
 *
 * Use the CAL MAC factory to configure the given context at
 * \a ctx_pu to be used with the MAC indicated by given
 * descriptor table entry at \a entry_ps.
 *
 * If the given entry does not contain a valid MAC descriptor,
 * #rba_BCL_ERR_UNSUPPORTED will be returned and the operation
 * has failed (i.e. the context remains invalid).
 *
 * If the factory was successful, #rba_BCL_RET_OK will be
 * returned and the context may be used for further
 * MAC operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Mac_Cal_Factory2(
		/*@out@*/ rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps );

#define rba_BCL_Mac_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"		

/*!
 * \brief CAL MAC: setup new key.
 * 	\param[in,out] ctx_pu	Pointer to context to be used.
 * 	\param[in] keyLen_l		Length of key at \a key_pau8, in bytes.
 * 	\param[in] key_pau8		Pointer to key buffer.
 * 	\return #rba_BCL_RET_OK			On success.
 *	\return #rba_BCL_ERR_KEY_LEN If \a keyLen_l too small.
 *	\return #rba_BCL_ERR_INT	Internal error.
 *
 * Setup a new key held in \a key_pau8 with length \a keyLen_l
 * to be used with later data streams.
 *
 * The allowed key lengths may be restricted by the underlying
 * primitive. Furthermore, the key length may be checked against
 * a minimum length (configuration setting). If the provided
 * key length does not comply with these requirements,
 * #rba_BCL_ERR_KEY_LEN will be returned and the call has failed.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given MAC by using any of the
 * MAC function factories, e.g. via a rba_BCL_Mac_Cal_Factory()
 * call.
 */
LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Mac_Cal_SetupKey(
		rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
		const size_t keyLen_l,
		const uint8 key_pau8[] );

/*!
 * \brief CAL MAC: start new MAC process.
 *	\param[in,out] ctx_pu		Pointer to context to be used.
 *	\param[in] totalInputLen_l	Total input length in bytes.
 *
 * Start the computation of a new message authentication
 * tag from an already keyed context at \a ctx_pu.
 * Data may be feed in by using the rba_BCL_Mac_Cal_Update()
 * function. The message digest value may be derived by
 * using the rba_BCL_Mac_Cal_Finish() function.
 *
 * Some MACs may be offline, i.e., they require the total
 * message length at the start of a data stream. For these
 * MACs, \a totalInputLen_l shall be set to this value.
 * For MACs that are online, the given value will be ignored.
 *
 * The supplied context at \a ctx_pu has to be keyed using
 * rba_BCL_Mac_Cal_SetupKey() prior to this call.
 */
LOCAL_INLINE
void rba_BCL_Mac_Cal_Start(
	    rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
	    const size_t totalInputLen_l );


/*!
 * \brief CAL MAC: data input function.
 *	\param[in,out] ctx_pu	Pointer to context to be used.
 *	\param[in] inputLen_l	Number of bytes to process.
 *	\param[in] input_pau8	Data to feed in, with length \a inputLen_l
 *							bytes.
 *
 * Update the already started context at \a ctx_pu
 * by feeding in \a inputLen_l bytes from buffer \a input_pau8.
 *
 * To speed up the computation, \a input_pau8 should follow the alignment
 * restrictions for #uint32 (if any) and \a inputLen_l should
 * be an integer multiple of four. Furthermore, \a inputLen_l should
 * be an integer multiple of the block length of the underlying
 * primitive for optimal results.
 *
 * The supplied context at \a ctx_pu has to be initialised
 * by using rba_BCL_Mac_Cal_Start() prior to this call.
 *
 * This function may be called multiple times before computing
 * the final message digest value using rba_BCL_Mac_Cal_Finish().
 */
LOCAL_INLINE
void rba_BCL_Mac_Cal_Update(
	    /*@unique@*/ rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
	    const size_t inputLen_l,
	    const uint8 input_pau8[] );


/*!
 * \brief CAL MAC: tag generation/verification function.
 *	\param[in,out] ctx_pu		Pointer to context to be used.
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
 *	\return #rba_BCL_ERR_INPUT_LEN	Total input length does not match initial value.
 *	\return #rba_BCL_ERR_TAG_LEN		\a tagLen_l too small.
 *	\return #rba_BCL_ERR_INVALID		\a tagLen_l too large.
 *	\return #rba_BCL_ERR_VERIFICATION_FAIL	(Possible only iff \a generateNotVerify_b is #FALSE):
 *										MAC tag verification failed. Thus, the message has
 *										been altered.
 *
 * Compute the message digest value of the context at \a ctx_pu
 * and truncate it to \a tagLen_l bytes.
 * If \a generateNotVerify_b is set to #TRUE, output the MAC
 * tag into \a tag_pau8.
 * If \a generateNotVerify_b is set to #FALSE, use the provided
 * MAC tag reference to perform MAC verification.
 *
 * The supplied context at \a ctx_pu has to be initialised using
 * rba_BCL_Mac_Cal_Start() or rba_BCL_Mac_Cal_Update() prior to this call.
 *
 * If the total input length exceeds the maximum allowed for
 * the underlying primitive, #rba_BCL_ERR_INPUT_LEN will be
 * returned and the context is invalid.
 * For offline MACs, i.e., MACs that need the total length
 * upfront, the underlying function will compare the total
 * length given in the rba_BCL_Mac_Cal_Start() call with the actually
 * number of input bytes. If there is a mismatch,
 * #rba_BCL_ERR_INPUT_LEN will be returned and the context is
 * invalid.
 * If \a tagLen_l is too small, #rba_BCL_ERR_TAG_LEN will be
 * returned and the call failed.
 * If \a tagLen_l is too large, #rba_BCL_ERR_INVALID will be
 * returned and the call failed.
 * On success, #rba_BCL_RET_OK will be returned.
 */
LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Mac_Cal_Finish(
	    rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
	    const size_t tagLen_l,
	    uint8 tag_pau8[],
	    const boolean generateNotVerify_b );

#define rba_BCL_Mac_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief CAL MAC: get maximum tag length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Maximum tag length in bytes.
 *
 * Fetch maximum tag length in bytes. As tag truncation is
 * supported, rba_BCL_Mac_Cal_Finish() will accept tag lengths smaller
 * than or equal to the result.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given MAC by using any of the MAC
 * factories, e.g. via a rba_BCL_Mac_Cal_Factory(), prior to this call.
 */
extern
size_t rba_BCL_Mac_Cal_GetTagLen(
		const rba_BCL_Mac_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL MAC: get block length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Input block length in bytes.
 *
 * Fetch block length. This can be used in rba_BCL_Mac_Cal_Update()
 * calls to speed up computation.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given MAC by using any of the MAC
 * factories, e.g. via a rba_BCL_Mac_Cal_Factory(), prior to this call.
 */
extern
size_t rba_BCL_Mac_Cal_GetBlockLen(
		const rba_BCL_Mac_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL MAC: get (maximum) key length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				(Maximum) key length in bytes.
 *
 * Fetch (maximum) key length of underlying primitive. While this may
 * be a fixed number for a number of primitives, others may
 * allow arbitrary lengths. In this case the returned value
 * will be the maximum meaningful value when taking other parameters
 * into account.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given MAC by using any of the MAC
 * factories, e.g. via a rba_BCL_Mac_Cal_Factory(), prior to this call.
 */
extern
size_t rba_BCL_Mac_Cal_GetKeyLen(
		const rba_BCL_Mac_Cal_Ctx_ut *ctx_pu );

#define rba_BCL_Mac_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

/************************************************************
 * Inline functions
 */
#include "rba_BCL_Mac_calmac_inl.h"


#endif /* RBA_BCL_MAC_CALMAC_H */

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
