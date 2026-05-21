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
 * $Name______:rba_BCL_Nae_calnae_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calnae_core.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for non-authenticated encryption: core types.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * Header file containing the core types necessary for the cryptography
 * abstraction layer interfaces for non-authenticated encryption (NAE)
 * mechanisms.
 * It contains everything that must be known from the underlying
 * primitives to construct a valid descriptor.
 *
 * If you want to use CAL, do not include this file directly.
 * Use nae/calnae.h instead.
 *
 * If you intend to use CAL DEM, i.e., *authenticated* encryption modes, use
 * dem/caldem.h instead.
 */
#ifndef RBA_BCL_NAE_CALNAE_CORE_H
#define RBA_BCL_NAE_CALNAE_CORE_H

#include "rba_BCL_Drbg_caldrbg.h"


/************************************************************
 * Type definitions
 */


/* forward declaration - will be defined in nae/calnae.h */
union rba_BCL_Nae_Cal_Ctx_u;


/*!
 * \brief Type definition for CAL Nae descriptor: Init.
 *
 * This is the type definition for the underlying Init function.
 * For more information, see rba_BCL_Nae_Cal_Factory().
 */
typedef
rba_BCL_Ret_t (*rba_BCL_Nae_Cal_Init_pft)(
		union rba_BCL_Nae_Cal_Ctx_u *ctx_pu,
		const rba_BCL_Cal_Id_t id,
		rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu );


/*!
 * \brief Type definition for CAL Nae descriptor: SetupKey.
 *
 * This is the type definition for the underlying SetupKey function.
 * For more information, see rba_BCL_Nae_Cal_SetupKey().
 */
typedef
rba_BCL_Ret_t (*rba_BCL_Nae_Cal_SetupKey_pft)(
		union rba_BCL_Nae_Cal_Ctx_u *ctx_pu,
		const size_t keyLen_l,
		const uint8 key_pau8[] );


/*!
 * \brief Type definition for CAL Nae descriptor: Encrypt/DecryptStart.
 *
 * This is the type definition for the underlying EncryptStart and DecryptStart
 * functions.
 * For more information, see rba_BCL_Nae_Cal_EncryptStart() and
 * rba_BCL_Nae_Cal_DecryptStart().
 */
typedef
rba_BCL_Ret_t (*rba_BCL_Nae_Cal_CryptStart_pft)(
		union rba_BCL_Nae_Cal_Ctx_u *ctx_pu,
		const size_t nonceLen_l,
		const uint8 nonce_pau8[],
		const size_t totalInputLen_l );


/*!
 * \brief Type definition for CAL Nae descriptor: Encrypt/DecryptUpdate.
 *
 * This is the type definition for the underlying EncryptUpdate and
 * DecryptUpdate functions.
 * For more information, see rba_BCL_Nae_Cal_EncryptUpdate() and
 * rba_BCL_Nae_Cal_DecryptUpdate().
 */
typedef
void (*rba_BCL_Nae_Cal_CryptUpdate_pft)(
		union rba_BCL_Nae_Cal_Ctx_u *ctx_pu,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );


/*!
 * \brief Type definition for CAL Nae descriptor: Encrypt/DecryptFinish.
 *
 * This is the type definition for the underlying EncryptFinish and
 * DecryptFinish functions.
 * For more information, see rba_BCL_Nae_Cal_EncryptFinish() and
 * rba_BCL_Nae_Cal_DecryptFinish().
 */

typedef
rba_BCL_Ret_t (*rba_BCL_Nae_Cal_CryptFinish_pft)(
		union rba_BCL_Nae_Cal_Ctx_u *ctx_pu,
		const size_t inputLen_l,
		const uint8 input_pau8[],
		size_t *outputLen_pl,
		uint8 output_pau8[] );


/*!
 * \brief Type definition for CAL Nae descriptor: Get*Len.
 *
 * This is the type definition for the underlying getter functions.
 * For more information, see rba_BCL_Nae_Cal_GetBlockLen(), rba_BCL_Nae_Cal_GetKeyLen(),
 * rba_BCL_Nae_Cal_GetNonceLen().
 */
typedef
size_t (*rba_BCL_Nae_Cal_Getter_pft)(
		const union rba_BCL_Nae_Cal_Ctx_u *ctx_pu );


/*!
 * \brief CAL interface descriptor type for non-authenticated encryption
 *        mechanisms
 *
 * Interface descriptor for cryptography abstraction layer for non-authenticated
 * encryption mechanisms, i.e., the set of methods and attributes that are
 * the same for a given CAL Nae mechanism class.
 *
 * It shall be constructed in a way such that a cast from this type to
 * #rba_BCL_Cal_Descr_st is always valid.
 */
typedef struct rba_BCL_Nae_Cal_Descr_s
{
	const rba_BCL_Cal_Descr_st				genDescr_s;
	const rba_BCL_Nae_Cal_Init_pft			Init_pf;			/* may be NULL_PTR */
	const rba_BCL_Nae_Cal_SetupKey_pft		SetupKey_pf;
	const rba_BCL_Nae_Cal_CryptStart_pft	CryptStart_pf;
	const rba_BCL_Nae_Cal_CryptUpdate_pft	EncryptUpdate_pf;
	const rba_BCL_Nae_Cal_CryptFinish_pft	EncryptFinish_pf;
#if (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1)
	const rba_BCL_Nae_Cal_CryptUpdate_pft	DecryptUpdate_pf;
	const rba_BCL_Nae_Cal_CryptFinish_pft	DecryptFinish_pf;
#endif /* (rba_BCL_CONFIG_Nae_WITH_DECRYPTION == 1) */
	const rba_BCL_Nae_Cal_Getter_pft		GetBlockLen_pf;
	const rba_BCL_Nae_Cal_Getter_pft		GetKeyLen_pf;
	const rba_BCL_Nae_Cal_Getter_pft		GetNonceLen_pf;
} rba_BCL_Nae_Cal_Descr_st;


/************************************************************
 * C preprocessor definitions
 */


/*!
 * \brief Maximum block length
 *
 * This definition can be used to get the maximum block length (in bytes) of all
 * configured NAEs.
 *
 * Important: The actual computation will be carried out through inclusion of
 *   all underlying header files in nae/calnae.h. Thus, you have to include
 *   nae/calnae.h instead of nae/calnae_core.h directly.
 */
#define rba_BCL_Nae_Cal_MAX_BLOCK_LEN	0


/*!
 * \brief Maximum key length
 *
 * This definition can be used to get the maximum key length (in bytes) of all
 * configured NAEs.
 *
 * Important: The actual computation will be carried out through inclusion of
 *   all underlying header files in nae/calnae.h. Thus, you have to include
 *   nae/calnae.h instead of nae/calnae_core.h directly.
 */
#define rba_BCL_Nae_Cal_MAX_KEY_LEN		0


/*!
 * \brief Maximum nonce length
 *
 * This definition can be used to get the maximum nonce length (in bytes) of all
 * configured NAEs.
 *
 * Important: The actual computation will be carried out through inclusion of
 *   all underlying header files in nae/calnae.h. Thus, you have to include
 *   nae/calnae.h instead of nae/calnae_core.h directly.
 */
#define rba_BCL_Nae_Cal_MAX_NONCE_LEN	0


/************************************************************
 * Public declarations
 */


#endif /* RBA_BCL_NAE_CALNAE_CORE_H */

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
