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
 * $Name______:rba_BCL_Blkc_Aes128v21$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


















































































































































/****************************************************************
 * $Id: c8fefc241e5c587bf1075f7b909ef1f7cc4bd1a6 $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief Aes128, variant 21 block cipher public header file.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH 
 *         <robert.szerwinski@de.bosch.com>
 *
 * Public header file for the Advanced Encryption Standard
 * block cipher primitive.

 *
 * \example blkc/Aes128v21_example.c

 */
#ifndef RBA_BCL_BLKC_Aes128v21_H
#define RBA_BCL_BLKC_Aes128v21_H

#include "rba_BCL_Core_core.h"
#if (rba_BCL_CONFIG_Blkc_WITH_CAL == 1)
#  include "rba_BCL_Blkc_calblkc_core.h"
#endif



/*!
 * \brief Block length of Aes128v21
 *
 * Block cipher block length, in bytes.
 */
#define rba_BCL_Blkc_Aes128v21_BLOCK_LEN		(128/8)


/*!
 * \brief Key length of Aes128v21
 *
 * Block cipher key length, in bytes.
 * I.e., number of bytes needed to store the secret
 * key for Aes128v21 with 128 bit key length.
 */
#define rba_BCL_Blkc_Aes128v21_KEY_LEN			(128/8)

/* forward declaration */
struct rba_BCL_Blkc_Aes128v21_Ctx_s;

#define rba_BCL_Blkc_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"




/*!
 * \brief Aes128v21 key schedule
 *	\param[out] ctx_ps	Pointer to Aes128v21 context to use.
 *	\param[in] key_pau8	Pointer to secret key to use.
 *
 * Compute key schedule (if needed) for all rounds from
 * secret key and store in context for later use by
 * rba_BCL_Blkc_Aes128v21_Encrypt() and/or rba_BCL_Blkc_Aes128v21_Decrypt().
 *
 * The secret key in \a key_pau8 shall have exactly
 * #rba_BCL_Blkc_Aes128v21_KEY_LEN bytes length.
 */
extern
void rba_BCL_Blkc_Aes128v21_KeySchedule(
    /*@out@*/ struct rba_BCL_Blkc_Aes128v21_Ctx_s *ctx_ps,
    const uint8 key_pau8[rba_BCL_Blkc_Aes128v21_KEY_LEN] );




/*!
 * \brief Encrypt one block using Aes128v21
 *	\param[in]  ctx_ps			Pointer to context.
 *	\param[in]  plain_pau8		Pointer to plain text block to
 *                              be encrypted.
 *	\param[out] cipher_pau8 	Buffer that will hold the resulting
 *                              cipher text block.
 *
 * Encrypt one (plain text) block of #rba_BCL_Blkc_Aes128v21_BLOCK_LEN bytes
 * at \a plain_pau8 to one cipher text block \a cipher_pau8 of
 * same size.
 *
 * The supplied context at \a ctx_ps has to be already keyed (using
 * rba_BCL_Blkc_Aes128v21_KeySchedule()) prior to this call.
 *
 * \a plain_pau8 and \a cipher_pau8 may be aliased.
 */
extern
void rba_BCL_Blkc_Aes128v21_Encrypt(
	    struct rba_BCL_Blkc_Aes128v21_Ctx_s *ctx_ps,
	    const uint8 plain_pau8[rba_BCL_Blkc_Aes128v21_BLOCK_LEN],
	    /*@out@*/ uint8 cipher_pau8[rba_BCL_Blkc_Aes128v21_BLOCK_LEN] );


#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)

/*!
 * \brief Decrypt one block using Aes128v21
 *	\param[in]  ctx_ps			Pointer to context.
 *	\param[in]  cipher_pau8		Pointer to cipher text block to
 *                              be decrypted.
 *	\param[out] plain_pau8		Buffer that will hold the resulting
 *                              plain text block.
 *
 * Decrypt one (cipher text) block of #rba_BCL_Blkc_Aes128v21_BLOCK_LEN bytes
 * at \a cipher_pau8 to one (plain text) block \a plain_pau8 of
 * same size.
 *
 * The supplied context at \a ctx_ps has to be already keyed (using
 * rba_BCL_Blkc_Aes128v21_KeySchedule()) prior to this call.
 *
 * \a plain_pau8 and \a cipher_pau8 may be aliased.
 */
extern
void rba_BCL_Blkc_Aes128v21_Decrypt(
	    struct rba_BCL_Blkc_Aes128v21_Ctx_s *ctx_ps,
	    const uint8 cipher_pau8[rba_BCL_Blkc_Aes128v21_BLOCK_LEN],
	    /*@out@*/ uint8 plain_pau8[rba_BCL_Blkc_Aes128v21_BLOCK_LEN] );

#endif /* (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1) */

#define rba_BCL_Blkc_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

#if (rba_BCL_CONFIG_Blkc_WITH_CAL == 1)

/*!
 * \brief CAL descriptor for Aes128v21
 */

#define rba_BCL_Blkc_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 
 
extern
const rba_BCL_Blkc_Cal_Descr_st rba_BCL_Blkc_Aes128v21_calDescr_s;

#define rba_BCL_Blkc_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"

#if (rba_BCL_Blkc_Cal_MAX_BLOCK_LEN < rba_BCL_Blkc_Aes128v21_BLOCK_LEN)
#  undef rba_BCL_Blkc_Cal_MAX_BLOCK_LEN
#  define rba_BCL_Blkc_Cal_MAX_BLOCK_LEN rba_BCL_Blkc_Aes128v21_BLOCK_LEN
#endif

#if (rba_BCL_Blkc_Cal_MAX_KEY_LEN < rba_BCL_Blkc_Aes128v21_KEY_LEN)
#  undef rba_BCL_Blkc_Cal_MAX_KEY_LEN
#  define rba_BCL_Blkc_Cal_MAX_KEY_LEN rba_BCL_Blkc_Aes128v21_KEY_LEN
#endif

#endif /* (rba_BCL_CONFIG_Blkc_WITH_CAL == 1) */



/*!
 * \brief Context type for Aes128v21
 *
 * Context for Aes128 variant 21 with
 * 128 bit key length.
 */
typedef struct rba_BCL_Blkc_Aes128v21_Ctx_s
{
#if (rba_BCL_CONFIG_Blkc_WITH_CAL == 1)
	const rba_BCL_Blkc_Cal_Descr_st *descr_ps;
#endif /* (rba_BCL_CONFIG_Blkc_WITH_CAL == 1) */

    /*!
     * Key schedule for all rounds and pre-whitening
     *
     * Key schedule for 10 rounds, i.e.,
     * 11 (including pre-whitening) round
     * keys of #rba_BCL_Blkc_Aes128v21_BLOCK_LEN bytes each.
     */
	uint32	keySchedule_au32[44];
} rba_BCL_Blkc_Aes128v21_Ctx_st;


#endif /* RBA_BCL_BLKC_Aes128v21_H */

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