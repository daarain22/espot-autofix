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
 * $Name______:rba_BCL_Nae_padding$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: padding.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Block cipher padding mechanisms.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This header file contains the interfaces for all padding methods currently
 * supported.
 *
 * Let 0xLL denote a byte representing the number of padding bytes added.
 * Let 0xRi denote *different* bytes picked at random.
 *
 * We currently support the following padding types:
 *	- Zero padding (0x00*): add *zero* or more bytes 0x00. This scheme is
 *	  ambiguous in the sense that the message length cannot be recovered from
 *	  the padding. That is, upon decryption the receiver needs to know the
 *	  message length from other sources, such as a message length field.
 *	- PKCS#5 padding (0xLL*,0xLL): add one or more bytes 0xLL. Standardised in
 *	  PKCS#5:1999 sect. 6.1.1, PKCS#7:1993 sect. 10.3, and RFC1423 sect. 1.1.
 *	- ISO 10126-2 zero padding (0x00*,0xLL): add zero or more bytes 0x00,
 *	  followed by 0xLL. Standardised in BS ISO 10126-2:1991.
 *	- ISO 10126-2 random padding (0xRi*,0xLL): add zero or more random bytes,
 *	  followed by 0xLL. Standardised in BS ISO 10126-2:1991.
 *
 * However, we do currently NOT support:
 *	- Hash-style padding (0x80,0x00*): add one 0x80 byte, followed by zero or
 *	  more bytes 0x00. This is, e.g., standardised in SP800-38A, appendix A.
 *
 * Padding mechanisms will be selected from the NAE mechanism requiring
 * such a scheme.
 *
 * The current implementation may leak the padding length in the time domain
 * when padding a block.
 * The padding removal does NOT check the padding contents (except its length)
 * in order to be time-invariant.
 *
 * References:
 *	- NIST. Special Publication (SP) 800-38A: Recommendation for Block Cipher
 *	  Modes of Operation, Methods and Techniques. December 2001.
 *	- IETF. Request for Comments (RfC) 1423: Privacy Enhancement for Internet
 *	  Electronic Mail: Part III: Algorithms, Modes, and Identifiers. February
 *	  1993.
 *	- RSA Laboratories. PKCS#5 v2.0: Password-Based Cryptography Standard.
 *	  March 1999.
 *	- RSA Laboratories. PKCS#7 v1.5: Cryptographic Message Syntax Standard.
 *	  November 1993.
 *	- ISO. BS ISO 10126-2:1991: Banking -- Procedures for message encipherment
 *	  (wholesale) -- DEA algorithm. January 1992.
 */
#ifndef RBA_BCL_NAE_PADDING_H
#define RBA_BCL_NAE_PADDING_H

#include "rba_BCL_Drbg_caldrbg.h"


/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */

#define rba_BCL_Nae_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"	

/*!
 * \brief Add block cipher padding to block.
 * 	\param[in] paddingId		CAL identifier of padding scheme.
 * 	\param[in,out] drbgCtx_pu	Pointer to instantiated DRBG.
 * 	\param[in] blockLen_l		Block length of the block cipher, in bytes.
 * 	\param[in,out] usedLen_pl	IN: Pointer to number of bytes occupied at
 * 									\a block_pau8 before padding.
 * 								OUT: Pointer to number of bytes occupied at
 * 									\a block_pau8 after padding.
 * \param[in,out] block_pau8	Pointer to block to be padded.
 * \return #rba_BCL_RET_OK				On success.
 * \return #rba_BCL_ERR_UNSUPPORTED	On failure: padding scheme not supported.
 * \return #rba_BCL_ERR_ENTROPY_EXHAUST On failure: DRBG is exhausted.
 *
 * Add padding (method specified by CAL ID \a paddingId) to block at
 * \a block_pau8, having total length \a blockLen_l, and \a *usedLen_pl bytes
 * are already occupied. On successful return, \a *usedLen_pl will hold the
 * number of bytes valid at \a block_pau8 after padding, i.e., either zero
 * or \a blockLen_l.
 *
 * Some padding schemes, e.g. ISO 10126-2 random padding, require random
 * numbers. In this case, \a drbgCtx_pu needs to point to an already
 * instantiated DRBG. Otherwise, \a drbgCtx_pu may be #NULL_PTR.
 *
 * - On success, returns #rba_BCL_RET_OK.
 * - If the padding scheme selected with \a paddingId is invalid or not
 *   supported, return #rba_BCL_ERR_UNSUPPORTED. The content of \a *usedLen_pl
 *   may be undefined.
 * - If random numbers were needed, but no DRBG has been supplied, return
 *   #rba_BCL_ERR_UNSUPPORTED. The content of \a *usedLen_pl may be undefined.
 * - If the entropy in the given DRBG has been exhausted, returns
 *   #rba_BCL_ERR_ENTROPY_EXHAUST. The content of \a *usedLen_pl and \a block_pau8
 *   may be undefined.
 *
 * Note that \a blockLen_l is limited to 255. This is a limitation of the
 * padding schemes and will neither be checked nor enforced.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_Padding_PadBlock(
		const rba_BCL_Cal_Id_t paddingId,
		/*@null@*/ rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu,
		const size_t blockLen_l,
		size_t *usedLen_pl,
		uint8 block_pau8[] );


/*!
 * \brief Remove block cipher padding from block.
 * 	\param[in] paddingId		CAL identifier of padding scheme.
 * 	\param[in,out] usedLen_pl	IN: Pointer to block length of the block cipher,
 * 									in bytes.
 * 								OUT: Pointer to number of valid bytes.
 * 	\param[in] block_pau8		Pointer to block with length \a blockLen_l.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_PADDING	If padding is invalid.
 *
 * Parse the padding (method specified by \a paddingId) given in the block at
 * \a block_pau8, with block length blockLen_l = \a *usedLen_pl, and store
 * resulting payload length at \a *usedLen_pl.
 *
 * Currently, we only enforce that 0 <= *usedLen_pl <= blockLen_l, that is, that
 * the result does not lead to a buffer overflow wrt. to the block length.
 *
 * - Returns #rba_BCL_RET_OK on success.
 * - Returns #rba_BCL_ERR_PADDING if the aforementioned condition is NOT met.
 *   \a *usedLen_pl is set to 0.
 *
 * Note that we do NOT:
 *	- check any of the other padding bytes. This tries to avoid a side channel
 *	  in the time domain that may result in a padding oracle and leak plain text
 *	  to the outside,
 *	- check whether *usedLen_pl != 0, for the same reason.
 */
extern
rba_BCL_Ret_t rba_BCL_Nae_Padding_RemovePadding(
		const rba_BCL_Cal_Id_t paddingId,
		size_t *usedLen_pl,
		const uint8 block_pau8[] );

#define rba_BCL_Nae_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"			

#endif /* RBA_BCL_NAE_PADDING_H */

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