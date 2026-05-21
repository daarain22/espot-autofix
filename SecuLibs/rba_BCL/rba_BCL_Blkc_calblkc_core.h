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
 * $Name______:rba_BCL_Blkc_calblkc_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calblkc_core.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for block ciphers: core types.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the core types necessary for the
 * cryptography abstraction layer interfaces for block ciphers.
 * It contains everything that must be known from the underlying
 * primitives to construct a valid descriptor.
 *
 * If you want to use CAL, do not include this file directly.
 * Use blkc/calblkc.h instead.
 */
#ifndef RBA_BCL_BLKC_CALBLKC_CORE_H
#define RBA_BCL_BLKC_CALBLKC_CORE_H

#include "rba_BCL_Core_cal.h"


/************************************************************
 * Type definitions
 */

/* forward declaration - will be defined in blkc/calblkc.h */
union rba_BCL_Blkc_Cal_Ctx_u;


typedef
void (*rba_BCL_Blkc_Cal_Init_pft)(
		union rba_BCL_Blkc_Cal_Ctx_u *ctx_pu );

typedef
void (*rba_BCL_Blkc_Cal_KeySchedule_pft)(
		union rba_BCL_Blkc_Cal_Ctx_u *ctx_pu,
		const uint8 key_pau8[] );

typedef
void (*rba_BCL_Blkc_Cal_Encrypt_pft)(
		union rba_BCL_Blkc_Cal_Ctx_u *ctx_pu,
		const uint8 plain_pau8[],
		uint8 cipher_pau8[] );

#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)
typedef
void (*rba_BCL_Blkc_Cal_Decrypt_pft)(
		union rba_BCL_Blkc_Cal_Ctx_u *ctx_pu,
		const uint8 cipher_pau8[],
		uint8 plain_pau8[] );
#endif /* (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1) */



/*!
 * \brief CAL interface descriptor type for block cipher primitives.
 *
 * Interface descriptor for cryptography abstraction layer
 * for block cipher primitives, i.e.,
 * the set of methods and attributes that are
 * the same for a given CAL block cipher class.
 *
 * It shall be constructed in a way such that a cast from
 * this type to rba_BCL_Cal_Descr_st is always valid.
 */
typedef struct rba_BCL_Blkc_Cal_Descr_s
{
	const rba_BCL_Cal_Descr_st				genDescr_s;
	const uint8							blockLen_u8;
	const uint8							keyLen_u8;
	const rba_BCL_Blkc_Cal_Init_pft			Init_pf;			/* may be NULL_PTR */
	const rba_BCL_Blkc_Cal_KeySchedule_pft	KeySchedule_pf;
	const rba_BCL_Blkc_Cal_Encrypt_pft		Encrypt_pf;
#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)
	const rba_BCL_Blkc_Cal_Decrypt_pft		Decrypt_pf;
#endif
} rba_BCL_Blkc_Cal_Descr_st;


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Maximum block length
 *
 * This definition can be used to get the maximum block
 * length (in bytes) of all configured ciphers.
 *
 * Important: The actual computation will be carried out
 *   through inclusion of all underlying header files in
 *   blkc/calblkc.h. Thus, you have to include blkc/calblkc.h
 *   instead of blkc/calblkc_core.h directly.
 */
#define rba_BCL_Blkc_Cal_MAX_BLOCK_LEN	0

/*!
 * \brief Maximum key length
 *
 * This definition can be used to get the maximum key
 * length (in bytes) of all configured ciphers.
 *
 * Important: The actual computation will be carried out
 *   through inclusion of all underlying header files in
 *   blkc/calblkc.h. Thus, you have to include blkc/calblkc.h
 *   instead of blkc/calblkc_core.h directly.
 */
#define rba_BCL_Blkc_Cal_MAX_KEY_LEN	0


/************************************************************
 * Public declarations
 */


#endif /* RBA_BCL_BLKC_CALBLKC_CORE_H */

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