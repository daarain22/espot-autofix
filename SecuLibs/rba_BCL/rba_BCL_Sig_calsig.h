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
 * $Name______:rba_BCL_Sig_calsig$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calsig.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Cryptography abstraction layer for SIG.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the cryptography abstraction
 * layer interfaces for digital signatures (SIG).
 *
 * Currently, no inline functions are used as the possible
 * speed gain is very small compared to the cost of public
 * key operations in general.
 *
 * \example sig/calsig_example.c
 */
#ifndef RBA_BCL_SIG_CALSIG_H
#define RBA_BCL_SIG_CALSIG_H

#include "rba_BCL_Sig_calsig_core.h"

#if (rba_BCL_CONFIG_Sig_WITH_PssMgf1Calv00 == 1)
#  include "rba_BCL_Sig_PssMgf1Calv00.h"
#endif
#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1)
#  include "rba_BCL_Sig_Pkcs1v1d5Calv00.h"
#endif



/************************************************************
 * Type definitions
 */

/*!
 * \brief CAL SIG: context type for verification.
 *
 * This union encapsulates all information necessary to use CAL
 * for digital signature verification, including the internal
 * state of all configured signature schemes to ensure that
 * the memory reserved is big enough to host the context
 * of any configured scheme.
 *
 * If CAL for digital signatures is enabled by configuration,
 * all low-level context types are required to be compatible,
 * i.e., it shall be valid to cast any context into a
 * #rba_BCL_Sig_Cal_Descr_st.
 */
typedef union rba_BCL_Sig_Cal_VerifyCtx_u
{
	const rba_BCL_Sig_Cal_Descr_st		*descr_ps;

#if (rba_BCL_CONFIG_Sig_WITH_PssMgf1Calv00_VERIFY == 1)
	rba_BCL_Sig_PssMgf1Calv00_VerifyCtx_st	ctx_PssMgf1Calv00_s;
#endif
#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00_VERIFY == 1)
	rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st	ctx_Pkcs1v1d5Calv00_s;
#endif
} rba_BCL_Sig_Cal_VerifyCtx_ut;



/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */

#define rba_BCL_Sig_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 
 
/*!
 * \internal
 * \brief CAL descriptor table for SIG.
 *
 * This is the CAL descriptor table that lists
 * all configured (i.e. supported) digital signature
 * schemes.
 *
 * For more information see #rba_BCL_Cal_DescrTabEntry_st.
 */
extern
const rba_BCL_Cal_DescrTabEntry_st rba_BCL_Sig_Cal_descrTable_as[];

#define rba_BCL_Sig_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 

#define rba_BCL_Sig_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

/*!
 * \brief CAL SIG verification: factory call preparation.
 * 	\param[out] ctx_pu		Pointer to context to be used.
 * 	\param[in] pubKey_pu 	Pointer to public key.
 *  \param[in] id			CAL identifier.
 *  \return #rba_BCL_RET_OK					On success.
 * 	\return #rba_BCL_ERR_INVALID		Error: Public key invalid.
 *  \return #rba_BCL_ERR_UNSUPPORTED	Error: Invalid SIG identifier.
 *
 * Prepare the CAL SIG factory to configure the given context at \a ctx_pu to be
 * used with the digital signature scheme indicated by the CAL identifier given
 * in \a id.
 * \a pubKey_pu shall point to a public key corresponding to the selected
 * scheme.
 *
 * 	- If successful, return #rba_BCL_RET_OK. The caller may go ahead calling
 * 	  rba_BCL_Sig_Cal_VerifyFactoryRun().
 * 	- If the public key is invalid, and/or cannot be used with the selected
 * 	  scheme, #rba_BCL_ERR_INVALID will be returned and the context is invalid.
 * 	- If the scheme selected by \a id is not available, the return
 * 	  code will be #rba_BCL_ERR_UNSUPPORTED and the operation has failed.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyFactoryPrepare(
		/*@out@*/ rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu,
		const rba_BCL_PkC_Cal_PubKey_ut *pubKey_pu,
		const rba_BCL_Cal_Id_t id );

/*!
 * \brief CAL SIG verification: factory call.
 * 	\param[in, out] ctx_pu	Pointer to context to be used.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Operation ongoing, call function again.
 * 	\return #rba_BCL_ERR_STATE	Error: called in invalid state.
 *
 * Actually compute the factory call, for the context at \a ctx_pu.
 *
 * 	- If #rba_BCL_RET_OK is returned, all computations have been completed
 * 	  and the caller may go ahead by verifying actual signatures using
 * 	  rba_BCL_Sig_Cal_VerifyPrepare().
 * 	- If #rba_BCL_RET_AGAIN is returned, additional operations have to
 * 	  be performed and one or more calls to rba_BCL_Sig_Cal_VerifyFactoryRun() are
 * 	  required.
 * 	- If #rba_BCL_ERR_STATE is returned, the context is in an invalid state for this
 * 	  function. The context remains valid and the caller may try again.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyFactoryRun(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu );


/*!
 * \brief CAL SIG verification: factory based on descriptor table entry.
 * 	\param[out] ctx_pu				Pointer to context to be used.
 * 	\param[in] pubKey_pu 			Pointer to public key.
 *  \param[in] entry_ps				Pointer to descriptor table entry.
 *  \return #rba_BCL_RET_OK					On success.
 * 	\return #rba_BCL_ERR_INVALID		Error: Public key invalid.
 *  \return #rba_BCL_ERR_UNSUPPORTED	Error: If no such signature scheme found.
 *
 * Prepare for the use of the CAL SIG factory to configure the given context at
 * \a ctx_pu to be used with the digital signature scheme indicated by given
 * descriptor table entry at \a entry_ps.
 * \a pubKey_pu shall point to a public key corresponding to the selected
 * scheme.
 *
 *	- If successful, return #rba_BCL_RET_OK. The caller may go ahead calling
 *	  rba_BCL_Sig_Cal_VerifyFactory2Run().
 * 	- If the given entry does not contain a valid SIG descriptor,
 * 	  #rba_BCL_ERR_UNSUPPORTED will be returned and the operation has failed (i.e.
 * 	  the context is invalid).
 *	- If the public key is invalid, and/or cannot be used with the selected
 *	  scheme, #rba_BCL_ERR_INVALID will be returned and the context is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyFactory2Prepare(
		/*@out@*/ rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu,
		const rba_BCL_PkC_Cal_PubKey_ut *pubKey_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps );


/*!
 * \brief CAL SIG verification: factory2 call.
 * 	\param[in, out] ctx_pu	Pointer to context to be used.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Operation ongoing, call function again.
 * 	\return #rba_BCL_ERR_STATE	Error: called in invalid state.
 *
 * Actually compute the factory call, for the context at \a ctx_pu.
 *
 * 	- If #rba_BCL_RET_OK is returned, all computations have been completed
 * 	  and the caller may go ahead by verifying actual signatures using
 * 	  rba_BCL_Sig_Cal_VerifyPrepare().
 * 	- If #rba_BCL_RET_AGAIN is returned, additional operations have to
 * 	  be performed and one or more calls to rba_BCL_Sig_Cal_VerifyFactory2Run() are
 * 	  required.
 * 	- If #rba_BCL_ERR_STATE is returned, the context is in an invalid state for this
 * 	  function. The context remains valid and the caller may try again.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyFactory2Run(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu );


/*!
 * \brief Prepare for CAL Sig signature verification.
 * 	\param[in,out] ctx_pu		Pointer to initialised CAL Sig context.
 * 	\param[in] hashLen_l		Length of hash buffer at \a hash_pau8, in bytes
 * 	\param[in] hash_pau8		Pointer to reference hash value.
 * 	\param[in] sigLen_l			Length of signature buffer at \a sig_pau8, in bytes.
 * 	\param[in] sig_pau8			Pointer to signature value.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INPUT_LEN	Error: signature or hash length invalid.
 * 	\return #rba_BCL_ERR_STATE		Error: called in invalid state.
 *
 * Prepare for a CAL Sig verification run using context at \a ctx_pu. It will be
 * verified whether the signature at \a sig_pau8 is valid with respect to the
 * public key and the given reference hash value of the message at \a hash_pau8.
 *
 * The actual computation will be done in rba_BCL_Sig_Cal_VerifyRun().
 * Thus, one or more calls to this function will be required before
 * the signature verification result can be fetched via
 * rba_BCL_Sig_Cal_VerifyGetResult().
 *
 * 	- Returns #rba_BCL_RET_OK if successful. Caller may go ahead calling
 * 	  rba_BCL_Sig_Cal_VerifyRun().
 * 	- Returns #rba_BCL_ERR_INPUT_LEN if
 * 		-# the hash value length does not match the configured hash function.
 * 		   Note that digest truncation is NOT allowed for digital signatures.
 * 		-# or, if the signature length does not fit to the public key.
 * 	- Returns #rba_BCL_ERR_STATE if the context is in an invalid state
 * 	  for this function.
 *
 * In all error cases, the context remains valid and the caller may
 * try again.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyPrepare(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu,
		const size_t hashLen_l,
		const uint8 hash_pau8[],
		const size_t sigLen_l,
		const uint8 sig_pau8[] );


/*!
 * \brief Compute next chunk of CAL Sig signature verification.
 * 	\param[in,out] ctx_pu		Pointer to prepared context.
 * 	\return #rba_BCL_RET_OK				Operation done.
 * 	\return #rba_BCL_RET_AGAIN			Additional computations necessary.
 * 	\return #rba_BCL_ERR_STATE		Error: called in invalid state.
 *
 * Compute the next chunk of the prepared or ongoing signature
 * verification operation for the context at \a ctx_pu.
 *
 * 	- If #rba_BCL_RET_OK is returned, all computations have been completed
 * 	  and the caller may go ahead by fetching the result via
 * 	  rba_BCL_Sig_Cal_VerifyGetResult().
 * 	- If #rba_BCL_RET_AGAIN is returned, additional operations have to
 * 	  be performed and one or more calls to rba_BCL_Sig_Cal_VerifyRun()
 * 	  are required.
 * 	- If #rba_BCL_ERR_STATE is returned, the context is in an invalid
 * 	  state for this function. The context remains valid and the
 * 	  caller may try again.
 */
extern
rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyRun(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu );


/*!
 * \brief Get CAL Sig signature verification result.
 * 	\param[in] ctx_pu		Pointer to context.
 * 	\return #TRUE			If verification was successful.
 * 	\return #FALSE			If an error occurred -or- verification was not
 * 							successful.
 *
 * Get the result of the verification operation done in \a ctx_pu.
 * Use this function after the whole operation has been finished,
 * i.e., after the last call to rba_BCL_Sig_Cal_VerifyRun() returned #rba_BCL_RET_OK.
 */
extern
boolean rba_BCL_Sig_Cal_VerifyGetResult(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu );

#define rba_BCL_Sig_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 

/************************************************************
 * Inline functions
 */



#endif /* RBA_BCL_SIG_CALSIG_H */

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
