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
 * $Name______:rba_BCL_Drbg_caldrbg$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: caldrbg.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Cryptography abstraction layer for DRBGs.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the cryptography abstraction layer interfaces for
 * deterministic random bit generators (DRBGs).
 *
 * The functions and parameters are named with respect to the notation used in:
 *	- NIST Special Publication 800-90 (SP800-90): Recommendation for
 *	  Random Number Generation Using Deterministic Random Bit Generators.
 *	  Revised version, March 2007.
 *
 * \example drbg/caldrbg_example.c
 */
#ifndef RBA_BCL_DRBG_CALDRBG_H
#define RBA_BCL_DRBG_CALDRBG_H

#include "rba_BCL_Drbg_caldrbg_core.h"

#if (rba_BCL_CONFIG_Drbg_WITH_Sp800d90HashCalv00 == 1)
#  include "rba_BCL_Drbg_Sp800d90HashCalv00.h"
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20BlkcCalv00 == 1)
#  include "rba_BCL_Drbg_Ais20BlkcCalv00.h"
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20HashCalv00 == 1)
#  include "rba_BCL_Drbg_Ais20HashCalv00.h"
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v00 == 1)
#  include "rba_BCL_Drbg_Ais20Lcg64v00.h"
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v10 == 1)
#  include "rba_BCL_Drbg_Ais20Lcg64v10.h"
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v11 == 1)
#  include "rba_BCL_Drbg_Ais20Lcg64v11.h"
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lfsr64v00 == 1)
#  include "rba_BCL_Drbg_Ais20Lfsr64v00.h"
#endif


/************************************************************
 * Type definitions
 */

/*!
 * \brief CAL DRBG: context type.
 *
 * This union encapsulates all information necessary to use CAL for DRBGs,
 * including the internal state of all configured DRBG primitives to ensure
 * that the memory reserved is big enough to host the context of any
 * configured DRBG.
 *
 * If CAL for DRBGs is enabled by configuration, all low-level context types
 * are required to be compatible, i.e., it shall be valid to cast any
 * context into a rba_BCL_Drbg_Cal_Descr_st.
 */
typedef union rba_BCL_Drbg_Cal_Ctx_u
{
	const rba_BCL_Drbg_Cal_Descr_st		*descr_ps;

#if (rba_BCL_CONFIG_Drbg_WITH_Sp800d90HashCalv00 == 1)
	rba_BCL_Drbg_Sp800d90HashCalv00_Ctx_st	ctx_Sp800d90HashCalv00_s;
#endif

#if (rba_BCL_CONFIG_Drbg_WITH_Ais20BlkcCalv00 == 1)
	rba_BCL_Drbg_Ais20BlkcCalv00_Ctx_st		ctx_Ais20BlkcCalv00_s;
#endif

#if (rba_BCL_CONFIG_Drbg_WITH_Ais20HashCalv00 == 1)
	rba_BCL_Drbg_Ais20HashCalv00_Ctx_st		ctx_Ais20HashCalv00_s;
#endif

#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v00 == 1)
	rba_BCL_Drbg_Ais20Lcg64v00_Ctx_st		ctx_Ais20Lcg64v00_s;
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v10 == 1)
	rba_BCL_Drbg_Ais20Lcg64v10_Ctx_st		ctx_Ais20Lcg64v10_s;
#endif

#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v11 == 1)
	rba_BCL_Drbg_Ais20Lcg64v11_Ctx_st		ctx_Ais20Lcg64v11_s;
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lfsr64v00 == 1)
	rba_BCL_Drbg_Ais20Lfsr64v00_Ctx_st		ctx_Ais20Lfsr64v00_s;
#endif
} rba_BCL_Drbg_Cal_Ctx_ut;



/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */

#define rba_BCL_Drbg_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

/*!
 * \internal
 * \brief CAL descriptor table for DRBGs.
 *
 * This is the CAL descriptor table that lists all configured (i.e. at runtime
 * supported) DRBGs.
 *
 * For more information, see the declaration of #rba_BCL_Cal_DescrTabEntry_st.
 */
extern const
rba_BCL_Cal_DescrTabEntry_st rba_BCL_Drbg_Cal_descrTable_as[];

#define rba_BCL_Drbg_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

#define rba_BCL_Drbg_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

/*!
 * \brief CAL DRBG: factory call.
 * 	\param[out] ctx_pu				Pointer to context to be used.
 *  \param[in] id					CAL identifier.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	If DRBG not found.
 *
 * Use the CAL DBRG factory to configure the given context at \a ctx_pu to be
 * used with the DRBG mechanism indicated by the CAL identifier given in
 * \a id. If the underlying module requires an Init call, this is included
 * in the factory.
 *
 *	- If such a DBRG is not available, the return code will be
 *		#rba_BCL_ERR_UNSUPPORTED and the operation has failed.
 *	- If the factory was successful, #rba_BCL_RET_OK will be returned and the context
 *		may be used for further DRBG operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Drbg_Cal_Factory(
		/*@out@*/ rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id );

/*!
 * \brief CAL DRBG: factory based on descriptor table entry.
 * 	\param[out] ctx_pu				Pointer to context to be used.
 *  \param[in] entry_ps				Pointer to descriptor table entry.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	If DRBG not found.
 *
 * Use the CAL DRBG factory to configure the given context at \a ctx_pu to be
 * used with the DRBG mechanism indicated by given descriptor table entry at
 * \a entry_ps.
 * If the underlying module requires an Init call, this is included
 * in the factory.
 *
 *	- If the given entry does not contain a valid DRBG descriptor,
 *		#rba_BCL_ERR_UNSUPPORTED will be returned and the operation has failed
 *		(i.e. the context remains invalid).
 *	- If the factory was successful, #rba_BCL_RET_OK will be returned and the context
 *		may be used for further DBRG operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Drbg_Cal_Factory2(
		/*@out@*/ rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps );

#define rba_BCL_Drbg_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
		
/*!
 * \brief CAL DRBG: Instantiate new DRBG.
 *	\param[in,out] ctx_pu			Pointer to initialised context.
 *	\param[in] entropyInputLen_l	Length of buffer at \a entropyInput_pau8
 *                                  in bytes.
 *	\param[in] entropyInput_pau8	Buffer containing the initial entropy.
 *	\param[in] nonceLen_l			Length of buffer at \a nonce_pau8 in bytes.
 *	\param[in] nonce_pau8			Buffer containing the (optional) nonce.
 *	\return #rba_BCL_RET_OK					On success.
 *	\return #rba_BCL_ERR_UNSUPPORTED	On failure: unsupported inputs.
 *	\return #rba_BCL_ERR_ENTROPYINPUT	On failure: given entropy insufficient.
 *
 * Instantiate a new DRBG, i.e. reset the given context at \a ctx_pu and do
 * initial seeding with the entropy provided at \a entropy_pau8, with
 * length equal to \a entropyInputLen_l and the nonce provided at \a nonce_pau8,
 * with length \a nonceLen_l.
 *
 * The underlying mechanism may only support a fixed entropy input length.
 * Furthermore, the underlying mechanism may or may not support nonces.
 * In the latter case, \a nonceLen_l shall be zero.
 * If the caller needs a personalisation string, he shall encode it into the
 * nonce parameter.
 *
 *	- If the DRBG has been instantiated successfully, #rba_BCL_RET_OK will be returned
 *   and one or multiple calls to rba_BCL_Drbg_Cal_Generate() may be used to retrieve
 *   pseudo random bytes. In between, rba_BCL_Drbg_Cal_Reseed() may be used to add
 *   additional entropy to the DRBG (if supported).
 *	- If an unsupported nonce (length) or entropy input length has been passed,
 *   return #rba_BCL_ERR_UNSUPPORTED. The context remains initialised.
 *	- If the given entropy is insufficient, e.g., wrt. a security bound for the
 *   underlying mechanism, return #rba_BCL_ERR_ENTROPYINPUT. The context remains
 *   initialised.
 */
LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Drbg_Cal_Instantiate(
		rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
		const size_t entropyInputLen_l,
		const uint8 entropyInput_pau8[],
		const size_t nonceLen_l,
		const uint8 nonce_pau8[] );

/*!
 * \brief CAL DRBG: Add additional entropy.
 * 	\param[in,out] ctx_pu			Pointer to valid context.
 * 	\param[in] entropyInputLen_l	Length of buffer at \a entropyInput_pau8,
 * 									in bytes.
 *  \param[in] entropyInput_pau8	Pointer to additional entropy input.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	On failure: unsupported inputs.
 *  \return #rba_BCL_ERR_UNSUPPORTED	On failure: if reseeding is not supported.
 *	\return #rba_BCL_ERR_ENTROPYINPUT	On failure: given entropy insufficient.
 *
 * Add the additional input entropy provided at \a entropyInput_pau8, with
 * length \a entropyInputLen_l to the current state of the DRBG. This may be
 * interleaved arbitrarily with calls to rba_BCL_Drbg_Cal_Generate().
 * The underlying mechanism may only support a fixed entropy length.
 *
 *	- If the reseeding operation was successful, #rba_BCL_RET_OK will be returned and
 *   one or multiple calls to rba_BCL_Drbg_Cal_Generate() may be used to retrieve
 *   pseudo random bytes. In between, rba_BCL_Drbg_Cal_Reseed() may be used to add
 *   additional entropy to the DRBG (if supported).
 *	- If the underlying mechanisms does NOT support reseeding,
 *   #rba_BCL_ERR_UNSUPPORTED will be returned and the context remains valid.
 *   However, no additional entropy has been added.
 *	- If the underlying mechanism does NOT support the provided entropy length,
 *   #rba_BCL_ERR_UNSUPPORTED will be returned and the context remains valid.
 *   However, no additional entropy has been added.
 *	- If the given entropy is insufficient, e.g., wrt. a security bound for the
 *   underlying mechanism, return #rba_BCL_ERR_ENTROPYINPUT. The context remains
 *   initialised.
 */
LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Drbg_Cal_Reseed(
		rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
	    const size_t entropyInputLen_l,
	    const uint8 entropyInput_pau8[] );


/*!
 * \brief CAL DRBG: Generate randomness.
 *	\param[in,out] ctx_pu				Pointer to valid context.
 *	\param[in] pseudoRandomBytesLen_l	Length of buffer at
 *                                      \a pseudoRandomBytes_pau8 in bytes.
 *	\param[out] pseudoRandomBytes_pau8	Pointer to result buffer.
 *	\return #rba_BCL_RET_OK						On success.
 *	\return #rba_BCL_ERR_ENTROPY_EXHAUST	Failure. The entropy is exhausted.
 *
 * Generate new randomness using the underlying DRBG mechanism. The result
 * buffer at \a pseudoRandomBytes_pa8 has to be larger than or equal to
 * \a pseudoRandomBytesLen_l, i.e. this value will contains the number
 * of wanted random bytes after successfully completing the call.
 *
 *	- If the operation was successful, #rba_BCL_RET_OK will be returned and
 *   \a pseudoRandomBytesLen_l bytes at \a pseudoRandomBytes_pau8 have been
 *   filled with (pseudo-) randomness and the internal state has been updated.
 *	- If the entropy has been exhausted, #rba_BCL_ERR_ENTROPY_EXHAUST will be
 *   returned and the result buffer is invalid. Before being able to retrieve
 *   randomness using another call to rba_BCL_Drbg_Cal_Generate(), the caller has to
 *   re-instantiate or re-seed the DRBG with a fresh seed.
 */
LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Drbg_Cal_Generate(
		rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
		const size_t pseudoRandomBytesLen_l,
		/*@out@*/ uint8 pseudoRandomBytes_pau8[] );

		
#define rba_BCL_Drbg_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

/*!
 * \brief CAL DRBG: get state length.
 * 	\param[in] ctx_pu 	Pointer to valid context.
 * 	\return				State length of underlying primitive.
 *
 * Fetch (cryptography) state length of underlying primitive.
 *
 * The supplied context at \a ctx_pu has to configured for the use of a given
 * DRBG by using any of the CAL DRBG factories, e.g. via a rba_BCL_Drbg_Cal_Factory(),
 * prior to this call.
 */
extern
size_t rba_BCL_Drbg_Cal_GetStateLen(
	    const rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL DRBG: get minimum input entropy length.
 * 	\param[in] ctx_pu 	Pointer to valid context.
 * 	\return				Min. input entropy length of underlying primitive.
 *
 * Fetch minimum required input entropy length of underlying primitive.
 *
 * The supplied context at \a ctx_pu has to configured for the use of a given
 * DRBG by using any of the CAL DRBG factories, e.g. via a rba_BCL_Drbg_Cal_Factory(),
 * prior to this call.
 */
extern
size_t rba_BCL_Drbg_Cal_GetMinEntropyInputLen(
	    const rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL DRBG: get maximum input entropy length.
 * 	\param[in] ctx_pu 	Pointer to valid context.
 * 	\return				Max. input entropy length of underlying primitive.
 *
 * Fetch maximum supported input entropy length of underlying primitive.
 * If the underlying mechanism supports arbitrary length input, it will
 * return a value such as SIZE_T_MAX. That is, a caller shall NOT allocate
 * a buffer based on the size returned by this function.
 *
 * The supplied context at \a ctx_pu has to configured for the use of a given
 * DRBG by using any of the CAL DRBG factories, e.g. via a rba_BCL_Drbg_Cal_Factory(),
 * prior to this call.
 */
extern
size_t rba_BCL_Drbg_Cal_GetMaxEntropyInputLen(
	    const rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL DRBG: determine whether reseeding is supported
 * 	\param[in] ctx_pu 	Pointer to valid context.
 * 	\return				Whether reseeding is support by underlying primitive.
 *
 * Determine whether underlying primitive supports reseeding.
 *
 * The supplied context at \a ctx_pu has to be configured for the use of a given
 * DRBG by using any of the CAL DRBG factories, e.g. via a rba_BCL_Drbg_Cal_Factory(),
 * prior to this call.
 */
extern
boolean rba_BCL_Drbg_Cal_HasReseed(
		const rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu );

#define rba_BCL_Drbg_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

/************************************************************
 * Inline functions
 */
#include "rba_BCL_Drbg_caldrbg_inl.h"


#endif /* RBA_BCL_DRBG_CALDRBG_H */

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
 *   new file gnerated from rba_BCL generator by identical configuration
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