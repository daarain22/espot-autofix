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
 * $Class_____:C$
 * $Name______:rba_BCL_Nae_padding$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: padding.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Padding mechanisms for block cipher modes.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains all padding methods currently supported.
 *
 * Let 0xLL denote a byte representing the number of padding bytes added.
 * Let 0xRi denote *different* bytes picked at random.
 *
 * We currently support the following padding types:
 *  - Zero padding (0x00*): add *zero* or more bytes 0x00. This scheme is
 *    ambiguous in the sense that the message length cannot be recovered from
 *    the padding. That is, upon decryption the receiver needs to know the
 *    message length from other sources, such as a message length field.
 *  - PKCS#5 padding (0xLL*,0xLL): add one or more bytes 0xLL. Standardised in
 *    PKCS#5:1999 sect. 6.1.1, PKCS#7:1993 sect. 10.3, and RFC1423 sect. 1.1.
 *  - ISO 10126-2 zero padding (0x00*,0xLL): add zero or more bytes 0x00,
 *    followed by 0xLL. Standardised in BS ISO 10126-2:1991.
 *  - ISO 10126-2 random padding (0xRi*,0xLL): add zero or more random bytes,
 *    followed by 0xLL. Standardised in BS ISO 10126-2:1991.
 *
 * However, we do currently NOT support:
 *  - Hash-style padding (0x80,0x00*): add one 0x80 byte, followed by zero or
 *    more bytes 0x00. This is, e.g., standardised in SP800-38A, appendix A.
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
 *  - NIST. Special Publication (SP) 800-38A: Recommendation for Block Cipher
 *    Modes of Operation, Methods and Techniques. December 2001.
 *  - IETF. Request for Comments (RfC) 1423: Privacy Enhancement for Internet
 *    Electronic Mail: Part III: Algorithms, Modes, and Identifiers. February
 *    1993.
 *  - RSA Laboratories. PKCS#5 v2.0: Password-Based Cryptography Standard.
 *    March 1999.
 *  - ISO. BS ISO 10126-2:1991: Banking -- Procedures for message encipherment
 *    (wholesale) -- DEA algorithm. January 1992.
 */
#include "rba_BCL_Nae_padding.h"


/************************************************************
 * Private type definitions
 */


/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Private declarations
 */


/************************************************************
 * Private implementation
 */


/************************************************************
 * Public implementation
 */

#define rba_BCL_Nae_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"      
 
rba_BCL_Ret_t rba_BCL_Nae_Padding_PadBlock(
		const rba_BCL_Cal_Id_t paddingId,
		/*@null@*/ rba_BCL_Drbg_Cal_Ctx_ut *drbgCtx_pu,
		const size_t blockLen_l,
		size_t *usedLen_pl,
		uint8 block_pau8[] )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_UNSUPPORTED;
	size_t offset_l;
	uint8 padLen_u8, pad_u8;
#if (rba_BCL_CONFIG_Nae_WITH_PaddingIsoRand != 1)
	rba_BCL_Core_PARAM_UNUSED(drbgCtx_pu);
#endif


	offset_l = *usedLen_pl;
	padLen_u8 = (uint8)(blockLen_l - offset_l);

	/* write last padding byte */
	if( paddingId == rba_BCL_Cal_ID_NAE_PadZero)
	{
		block_pau8[blockLen_l-1] = (uint8)0x00;
	}
	else
	{
		block_pau8[blockLen_l-1] = padLen_u8;
	}

	/* set output length */
	if((paddingId != rba_BCL_Cal_ID_NAE_PadZero) || (*usedLen_pl > 0U))
	{
		*usedLen_pl = blockLen_l;
	}

	/* write remaining padding bytes, and check whether ID is valid */
	switch( paddingId )
	{
	case rba_BCL_Cal_ID_NAE_PadZero:
	case rba_BCL_Cal_ID_NAE_PadPkcs5:
	case rba_BCL_Cal_ID_NAE_PadIsoZero:
	{
		if( paddingId == rba_BCL_Cal_ID_NAE_PadPkcs5)
		{
			pad_u8 = padLen_u8;
		}
		else
		{
			pad_u8 = (uint8)0x00;
		}
		for( ; offset_l < (blockLen_l - 1U); offset_l++ )
		{
			block_pau8[offset_l] = pad_u8;
		}
		ret = rba_BCL_RET_OK;
		break;
	}
#if (rba_BCL_CONFIG_Nae_WITH_PaddingIsoRand == 1)
	case rba_BCL_Cal_ID_NAE_PadIsoRand:
	{
		if( drbgCtx_pu != NULL_PTR )
		{
			ret = rba_BCL_Drbg_Cal_Generate(
					drbgCtx_pu,
					(size_t)(padLen_u8 - 1U),
					&block_pau8[offset_l] );
		}
		break;
	}
#endif /* (rba_BCL_CONFIG_Nae_WITH_PaddingIsoRand == 1) */
	default:
	{
		/* error code already set */
		break;
	}
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_Nae_Padding_RemovePadding(
		const rba_BCL_Cal_Id_t paddingId,
		size_t *usedLen_pl,
		const uint8 block_pau8[] )
{
	rba_BCL_Ret_t ret = rba_BCL_RET_OK;
	size_t padLen_l = 0U, blockLen_l;


	blockLen_l = *usedLen_pl;
	if( paddingId != rba_BCL_Cal_ID_NAE_PadZero )
	{
		padLen_l = (size_t)(block_pau8[blockLen_l-1]);
		if( padLen_l > blockLen_l )
		{
			padLen_l = blockLen_l;
			ret = rba_BCL_ERR_PADDING;
		}
	}
	*usedLen_pl = blockLen_l - padLen_l;

	return ret;
}

#define rba_BCL_Nae_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"      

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