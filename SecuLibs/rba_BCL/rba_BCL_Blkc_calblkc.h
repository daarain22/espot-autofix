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
 * $Name______:rba_BCL_Blkc_calblkc$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calblkc.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Cryptography abstraction layer for block cipher primitives.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the cryptography abstraction
 * layer interfaces for block cipher primitives.
 *
 * \example blkc/calblkc_example.c
 */
#ifndef RBA_BCL_BLKC_CALBLKC_H
#define RBA_BCL_BLKC_CALBLKC_H

#include "rba_BCL_Blkc_calblkc_core.h"

#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v00 == 1)
#  include "rba_BCL_Blkc_Aes128v00.h"
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v01 == 1)
#  include "rba_BCL_Blkc_Aes128v01.h"
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v10 == 1)
#  include "rba_BCL_Blkc_Aes128v10.h"
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v11 == 1)
#  include "rba_BCL_Blkc_Aes128v11.h"
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v20 == 1)
#  include "rba_BCL_Blkc_Aes128v20.h"
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v21 == 1)
#  include "rba_BCL_Blkc_Aes128v21.h"
#endif


/************************************************************
 * Type definitions
 */

/*!
 * \brief CAL block cipher: context type.
 *
 * This union encapsulates all information necessary
 * to use CAL for block ciphers, including the internal
 * state of all configured block cipher primitives to
 * ensure that the memory reserved is big enough
 * to host the context of any configured block cipher.
 *
 * If CAL for block cipher is enabled by configuration,
 * all low-level context types are required to be
 * compatible, i.e., it shall be valid to cast any
 * context into a rba_BCL_Blkc_Cal_Descr_st.
 */
typedef union rba_BCL_Blkc_Cal_Ctx_u
{
	const rba_BCL_Blkc_Cal_Descr_st		*descr_ps;

#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v00 == 1)
	rba_BCL_Blkc_Aes128v00_Ctx_st		ctx_Aes128v00_s;
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v01 == 1)
	rba_BCL_Blkc_Aes128v01_Ctx_st		ctx_Aes128v01_s;
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v10 == 1)
	rba_BCL_Blkc_Aes128v10_Ctx_st		ctx_Aes128v10_s;
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v11 == 1)
	rba_BCL_Blkc_Aes128v11_Ctx_st		ctx_Aes128v11_s;
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v20 == 1)
	rba_BCL_Blkc_Aes128v20_Ctx_st		ctx_Aes128v20_s;
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v21 == 1)
	rba_BCL_Blkc_Aes128v21_Ctx_st		ctx_Aes128v21_s;
#endif
} rba_BCL_Blkc_Cal_Ctx_ut;



/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */
 
#define rba_BCL_Blkc_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

/*!
 * \internal
 * \brief CAL descriptor table for block ciphers.
 *
 * This is the CAL descriptor table that lists
 * all configured (i.e. supported) block ciphers.
 *
 * For more information, see the declaration of
 * rba_BCL_Cal_DescrTabEntry_st.
 */
 
extern const
rba_BCL_Cal_DescrTabEntry_st rba_BCL_Blkc_Cal_descrTable_as[];

#define rba_BCL_Blkc_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#define rba_BCL_Blkc_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief CAL block cipher: factory call.
 * 	\param[out] ctx_pu	Pointer to context to be used.
 *  \param[in] id		CAL identifier.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	If cipher not found.
 *
 * Use the CAL block cipher factory to configure
 * the given context at \a ctx_pu to be used with
 * the block cipher indicated by the CAL identifier
 * given in \a id. This will also include any
 * key-independent pre-processing steps.
 *
 * If such a cipher is not available, the return code
 * will be #rba_BCL_ERR_UNSUPPORTED and the operation has
 * failed.
 * If the factory was successful, #rba_BCL_RET_OK will be
 * returned and the context may be used for further
 * block cipher operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Blkc_Cal_Factory(
		/*@out@*/ rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id );

/*!
 * \brief CAL block cipher: factory based on descriptor table entry.
 * 	\param[out] ctx_pu	Pointer to context to be used.
 *  \param[in] entry_ps	Pointer to descriptor table entry.
 *  \return #rba_BCL_RET_OK					On success.
 *  \return #rba_BCL_ERR_UNSUPPORTED	If cipher not found.
 *
 * Use the CAL block cipher factory to configure
 * the given context at \a ctx_pu to be used with
 * the block cipher indicated by given descriptor
 * table entry at \a entry_ps. This will also include any
 * key-independent pre-processing steps.
 *
 * If the given entry does not contain a valid block
 * cipher descriptor, #rba_BCL_ERR_UNSUPPORTED will be returned
 * and the operation has failed (i.e. the context remains
 * invalid).
 * If the factory was successful, #rba_BCL_RET_OK will be
 * returned and the context may be used for further
 * block cipher operations from now on.
 */
extern
rba_BCL_Ret_t rba_BCL_Blkc_Cal_Factory2(
		/*@out@*/ rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps );

#define rba_BCL_Blkc_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"


/*!
 * \brief CAL block cipher: key schedule
 *	\param[in,out] ctx_pu	Pointer to context to use.
 *	\param[in] key_pau8	Pointer to secret key to use.
 *
 * Compute key schedule (if needed) for all rounds from
 * secret key and store in context for later use by
 * rba_BCL_Blkc_Cal_Encrypt() and/or rba_BCL_Blkc_Cal_Decrypt().
 *
 * The secret key in \a key_pau8 shall have exactly
 * the key length necessary for the underlying block cipher.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given block cipher by using any of the
 * block cipher factories, e.g. via a rba_BCL_Blkc_Cal_Factory()
 * call.
 *
 */
LOCAL_INLINE
void rba_BCL_Blkc_Cal_KeySchedule(
		rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const uint8 key_pau8[] );


/*!
 * \brief CAL block cipher: Encrypt one block.
 *	\param[in]  ctx_pu			Pointer to context.
 *	\param[in]  plain_pau8		Pointer to plain text block to
 *                              be encrypted.
 *	\param[out] cipher_pau8		Buffer that will hold the resulting
 *                              cipher text block.
 *
 * Encrypt one (plain text) block at \a plain_pau8 to
 * one cipher text block at \a cipher_pau8 of same size.
 * The size of both buffers has to match the exact block
 * size of the underlying block cipher.
 *
 * The supplied context at \a ctx_pu has to be keyed
 * using rba_BCL_Blkc_Cal_KeySchedule() prior to this call.
 *
 * \a plain_pau8 and \a cipher_pau8 may be aliased.
 */
LOCAL_INLINE
void rba_BCL_Blkc_Cal_Encrypt(
		rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const uint8 plain_pau8[],
		uint8 cipher_pau8[] );



#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)

/*!
 * \brief CAL block cipher: Decrypt one block.
 *	\param[in]  ctx_pu			Pointer to context.
 *	\param[in]  cipher_pau8		Pointer to cipher text block to
 *                              be decrypted.
 *	\param[out] plain_pau8		Buffer that will hold the resulting
 *                              plain text block.
 *
 * Decrypt one (cipher text) block at \a cipher_pau8 to
 * one plain text block at \a plain_pau8 of same size.
 * The size of both buffers has to match the exact block
 * size of the underlying block cipher.
 *
 * The supplied context at \a ctx_pu has to be keyed
 * using CalBlkc_KeySchedule() prior to this call.
 *
 * \a plain_pau8 and \a cipher_pau8 may be aliased.
 */
LOCAL_INLINE
void rba_BCL_Blkc_Cal_Decrypt(
		rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const uint8 cipher_pau8[],
		uint8 plain_pau8[] );

#endif /* (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1) */

#define rba_BCL_Blkc_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

/*!
 * \brief CAL block cipher: get block length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Block length of underlying primitive.
 *
 * Fetch block length of underlying primitive.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given block cipher by using any of the
 * block cipher factories, e.g. via a rba_BCL_Blkc_Cal_Factory(),
 * prior to this call.
 */
extern
size_t rba_BCL_Blkc_Cal_GetBlockLen(
		const rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu );


/*!
 * \brief CAL block cipher: get key length.
 * 	\param[in] ctx_pu 	Pointer to context.
 * 	\return				Key length of underlying primitive.
 *
 * Fetch key length of underlying primitive.
 *
 * The supplied context at \a ctx_pu has to configured
 * for the use of a given block cipher by using any of the
 * block cipher factories, e.g. via a rba_BCL_Blkc_Cal_Factory(),
 * prior to this call.
 */
extern
size_t rba_BCL_Blkc_Cal_GetKeyLen(
		const rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu );
		
#define rba_BCL_Blkc_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"


/************************************************************
 * Inline functions
 */
#include "rba_BCL_Blkc_calblkc_inl.h"


#endif /* RBA_BCL_BLKC_CALBLKC_H */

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
 *   Source Code version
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