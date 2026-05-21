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
 * $Name______:rba_BCL_Core_cal_id$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: cal_id.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL identifiers.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This header file includes the definition of the CAL
 * unique identifier type and the definition of the
 * currently assigned C preprocessor defines that
 * can be used to construct mechanism identifiers.
 *
 * Do not include this file directly, use core/cal.h
 * instead.
 */
#ifndef RBA_BCL_CORE_CAL_ID_H
#define RBA_BCL_CORE_CAL_ID_H


/************************************************************
 * Type definitions
 */

/*!
 * \brief CAL Identifier type.
 *
 * This type will be used where ever a concrete mechanism
 * has to be referenced by a unique identifier.
 * Per mechanism group, at minimum one bit has to be set
 * to make it possible to test mechanism group membership
 * by simply masking the relevant bits and testing for
 * zero.
 */
typedef uint32 rba_BCL_Cal_Id_t;


/************************************************************
 * C preprocessor definitions
 */

/*
 * Block cipher primitives
 */
#define rba_BCL_Cal_ID_BLKC_OFFSET	0U
#define rba_BCL_Cal_ID_BLKC_Aes128  ((rba_BCL_Cal_Id_t)(1U << rba_BCL_Cal_ID_BLKC_OFFSET))
#define rba_BCL_Cal_ID_BLKC_Aes192	((rba_BCL_Cal_Id_t)(2U << rba_BCL_Cal_ID_BLKC_OFFSET))
#define rba_BCL_Cal_ID_BLKC_Aes256	((rba_BCL_Cal_Id_t)(3U << rba_BCL_Cal_ID_BLKC_OFFSET))
#define rba_BCL_Cal_ID_BLKC_Des		((rba_BCL_Cal_Id_t)(4U << rba_BCL_Cal_ID_BLKC_OFFSET))	/* DEPRECATED */
#define rba_BCL_Cal_ID_BLKC_TDes2	((rba_BCL_Cal_Id_t)(5U << rba_BCL_Cal_ID_BLKC_OFFSET))
#define rba_BCL_Cal_ID_BLKC_TDes3	((rba_BCL_Cal_Id_t)(6U << rba_BCL_Cal_ID_BLKC_OFFSET))
										/* 7 not assigned */
#define rba_BCL_Cal_ID_MASK_BLKC	((rba_BCL_Cal_Id_t)(7U << rba_BCL_Cal_ID_BLKC_OFFSET))


/*
 * Hash functions
 */
#define rba_BCL_Cal_ID_HASH_OFFSET		(rba_BCL_Cal_ID_BLKC_OFFSET + 3U)
#define rba_BCL_Cal_ID_HASH_ShaOne160	((rba_BCL_Cal_Id_t)(1U << rba_BCL_Cal_ID_HASH_OFFSET))
#define rba_BCL_Cal_ID_HASH_Ripemd128	((rba_BCL_Cal_Id_t)(2U << rba_BCL_Cal_ID_HASH_OFFSET))	/* DEPRECATED */
#define rba_BCL_Cal_ID_HASH_Ripemd160	((rba_BCL_Cal_Id_t)(3U << rba_BCL_Cal_ID_HASH_OFFSET))
#define rba_BCL_Cal_ID_HASH_ShaTwo224	((rba_BCL_Cal_Id_t)(4U << rba_BCL_Cal_ID_HASH_OFFSET))
#define rba_BCL_Cal_ID_HASH_ShaTwo256	((rba_BCL_Cal_Id_t)(5U << rba_BCL_Cal_ID_HASH_OFFSET))
										/* 6, 7 not assigned */
#define rba_BCL_Cal_ID_MASK_HASH		((rba_BCL_Cal_Id_t)(7U << rba_BCL_Cal_ID_HASH_OFFSET))


/*
 * Non-authenticated encryption modes
 *	Bits used to indicate the padding scheme are reused
 *	to define schemes which do not need any padding.
 *
 *	IMPORTANT: schemes without padding have the same suffix encoded, which is
 *		used in rba_BCL_Nae_Cal_Factory2() and rba_BCL_Dem_Cal_Factory2() together with
 *		rba_BCL_Cal_ID_NAE_NOPADMASK to detect the applied encoding.
 */
#define rba_BCL_Cal_ID_NAE_OFFSET	(rba_BCL_Cal_ID_HASH_OFFSET + 3U)
#define rba_BCL_Cal_ID_NAE_Ecb		((rba_BCL_Cal_Id_t)(1U << rba_BCL_Cal_ID_NAE_OFFSET))		/* combine w/ padding scheme */
#define rba_BCL_Cal_ID_NAE_Cbc		((rba_BCL_Cal_Id_t)(2U << rba_BCL_Cal_ID_NAE_OFFSET))		/* combine w/ padding scheme */
#define rba_BCL_Cal_ID_NAE_Cfb		(((rba_BCL_Cal_Id_t)(((0U << 2U) + 3U) << rba_BCL_Cal_ID_NAE_OFFSET)))
#define rba_BCL_Cal_ID_NAE_Ofb		(((rba_BCL_Cal_Id_t)(((1U << 2U) + 3U) << rba_BCL_Cal_ID_NAE_OFFSET)))
#define rba_BCL_Cal_ID_NAE_Ctr32	(((rba_BCL_Cal_Id_t)(((2U << 2U) + 3U) << rba_BCL_Cal_ID_NAE_OFFSET)))
#define rba_BCL_Cal_ID_NAE_Xts		(((rba_BCL_Cal_Id_t)(((3U << 2U) + 3U) << rba_BCL_Cal_ID_NAE_OFFSET)))
#define rba_BCL_Cal_ID_MASK_NAE		(((rba_BCL_Cal_Id_t)(((3U << 2U) + 3U) << rba_BCL_Cal_ID_NAE_OFFSET)))
/* padding schemes (ECB and CBC only) */
#define rba_BCL_Cal_ID_NAE_PadZero	((rba_BCL_Cal_Id_t)((0U << 2U) << rba_BCL_Cal_ID_NAE_OFFSET))	/* zero padding */
#define rba_BCL_Cal_ID_NAE_PadPkcs5	((rba_BCL_Cal_Id_t)((1U << 2U) << rba_BCL_Cal_ID_NAE_OFFSET))	/* PKCS#5, RfC1423 */
#define rba_BCL_Cal_ID_NAE_PadIsoZero	((rba_BCL_Cal_Id_t)((2U << 2U) << rba_BCL_Cal_ID_NAE_OFFSET))	/* ISO 10126-2 */
#define rba_BCL_Cal_ID_NAE_PadIsoRand	((rba_BCL_Cal_Id_t)((3U << 2U) << rba_BCL_Cal_ID_NAE_OFFSET))	/* ISO 10126-2 */
#define rba_BCL_Cal_ID_NAE_PADMASK	((rba_BCL_Cal_Id_t)((3U << 2U) << rba_BCL_Cal_ID_NAE_OFFSET))
#define rba_BCL_Cal_ID_NAE_NOPADMASK	(rba_BCL_Cal_ID_MASK_NAE & (~rba_BCL_Cal_ID_NAE_PADMASK))


/*
 * Block cipher modes
 *	These defines exist for historic reasons and are deprecated.
 *	Implementers shall obtain identifiers from rba_BCL_Cal_ID_NAE_* instead.
 */
#if (rba_BCL_CONFIG_Dem_WITH_NAE_EMU == 1)
#  define rba_BCL_Cal_ID_BLKCM_Ecb		rba_BCL_Cal_ID_NAE_Ecb
#  define rba_BCL_Cal_ID_BLKCM_Cbc		rba_BCL_Cal_ID_NAE_Cbc
#  define rba_BCL_Cal_ID_BLKCM_Ctr32		rba_BCL_Cal_ID_NAE_Ctr32
#  define rba_BCL_Cal_ID_MASK_BLKCM		rba_BCL_Cal_ID_MASK_NAE
/* padding schemes (ECB and CBC only) */
#  define rba_BCL_Cal_ID_BLKCM_PadZero	rba_BCL_Cal_ID_NAE_PadZero
#  define rba_BCL_Cal_ID_BLKCM_PadPkcs5	rba_BCL_Cal_ID_NAE_PadPkcs5
#  define rba_BCL_Cal_ID_BLKCM_PadIsoZero	rba_BCL_Cal_ID_NAE_PadIsoZero
#  define rba_BCL_Cal_ID_BLKCM_PadIsoRand	rba_BCL_Cal_ID_NAE_PadIsoRand
#  define rba_BCL_Cal_ID_BLKCM_PADMASK	rba_BCL_Cal_ID_NAE_PADMASK
#endif /* (rba_BCL_CONFIG_Dem_WITH_NAE_EMU == 1) */



/*
 * MACs
 *	Bits used to indicate the padding scheme are reused
 *	to define schemes which have their own, fixed
 *	padding scheme.
 */
#define rba_BCL_Cal_ID_MAC_OFFSET		(rba_BCL_Cal_ID_NAE_OFFSET + 4U)
#define rba_BCL_Cal_ID_MAC_CbcMac1		((rba_BCL_Cal_Id_t)(1U << rba_BCL_Cal_ID_MAC_OFFSET))		/* ISO 9797-1, combine w/ padding scheme */
#define rba_BCL_Cal_ID_MAC_CbcMac2		((rba_BCL_Cal_Id_t)(2U << rba_BCL_Cal_ID_MAC_OFFSET))		/* ISO 9797-1, combine w/ padding scheme */
#define rba_BCL_Cal_ID_MAC_CbcMac3		((rba_BCL_Cal_Id_t)(3U << rba_BCL_Cal_ID_MAC_OFFSET))		/* ISO 9797-1, combine w/ padding scheme */
#define rba_BCL_Cal_ID_MAC_CbcMac4		((rba_BCL_Cal_Id_t)(4U << rba_BCL_Cal_ID_MAC_OFFSET))		/* ISO 9797-1, combine w/ padding scheme */
										/* CbcMac5 and CbcMac6 omitted (dual-channel variants) */
										/* 5, 6 not assigned */
#define rba_BCL_Cal_ID_MAC_Cmac			(((rba_BCL_Cal_Id_t)(((0U << 3U) + 7U) << rba_BCL_Cal_ID_MAC_OFFSET)))
#define rba_BCL_Cal_ID_MAC_Omac			(((rba_BCL_Cal_Id_t)(((1U << 3U) + 7U) << rba_BCL_Cal_ID_MAC_OFFSET)))
#define rba_BCL_Cal_ID_MAC_Hmac			(((rba_BCL_Cal_Id_t)(((2U << 3U) + 7U) << rba_BCL_Cal_ID_MAC_OFFSET)))
#define rba_BCL_Cal_ID_MAC_Gmac			(((rba_BCL_Cal_Id_t)(((3U << 3U) + 7U) << rba_BCL_Cal_ID_MAC_OFFSET)))
#define rba_BCL_Cal_ID_MASK_MAC			(((rba_BCL_Cal_Id_t)(((3U << 3U) + 7U) << rba_BCL_Cal_ID_MAC_OFFSET)))
/* padding schemes for CBCMACx */
#define rba_BCL_Cal_ID_MAC_Pad00		((rba_BCL_Cal_Id_t)((1U << 3U) << rba_BCL_Cal_ID_MAC_OFFSET))	/* ISO 9797-1 */
#define rba_BCL_Cal_ID_MAC_Pad80		((rba_BCL_Cal_Id_t)((2U << 3U) << rba_BCL_Cal_ID_MAC_OFFSET))	/* ISO 9797-1 */
#define rba_BCL_Cal_ID_MAC_PadL			((rba_BCL_Cal_Id_t)((3U << 3U) << rba_BCL_Cal_ID_MAC_OFFSET))	/* ISO 9797-1 */
#define rba_BCL_Cal_ID_MAC_PADMASK		((rba_BCL_Cal_Id_t)((3U << 3U) << rba_BCL_Cal_ID_MAC_OFFSET))	/* ISO 9797-1 */


/*
 * DRBGs
 */
#define rba_BCL_Cal_ID_DRBG_OFFSET		(rba_BCL_Cal_ID_MAC_OFFSET + 5U)
#define rba_BCL_Cal_ID_DRBG_Ais20Lfsr64	((rba_BCL_Cal_Id_t)(1U << rba_BCL_Cal_ID_DRBG_OFFSET))
#define rba_BCL_Cal_ID_DRBG_Ais20Lcg64		((rba_BCL_Cal_Id_t)(2U << rba_BCL_Cal_ID_DRBG_OFFSET))
#define rba_BCL_Cal_ID_DRBG_Ais20Blkc		((rba_BCL_Cal_Id_t)(3U << rba_BCL_Cal_ID_DRBG_OFFSET))
#define rba_BCL_Cal_ID_DRBG_Ais20Hash		((rba_BCL_Cal_Id_t)(4U << rba_BCL_Cal_ID_DRBG_OFFSET))
#define rba_BCL_Cal_ID_DRBG_Sp800d90Hash	((rba_BCL_Cal_Id_t)(5U << rba_BCL_Cal_ID_DRBG_OFFSET))
										/* 6,7 not assigned */
#define rba_BCL_Cal_ID_MASK_DRBG		((rba_BCL_Cal_Id_t)(7U << rba_BCL_Cal_ID_DRBG_OFFSET))


/*
 * Data encapsulation mechanisms /
 * authenticated encryption with associated data.
 */
#define rba_BCL_Cal_ID_DEM_OFFSET		(rba_BCL_Cal_ID_DRBG_OFFSET + 3U)
#define rba_BCL_Cal_ID_DEM_Nae			((rba_BCL_Cal_Id_t)(1U << rba_BCL_Cal_ID_DEM_OFFSET))	/* non-authenticated encryption */
#define rba_BCL_Cal_ID_DEM_Ccm			((rba_BCL_Cal_Id_t)(2U << rba_BCL_Cal_ID_DEM_OFFSET))
#define rba_BCL_Cal_ID_DEM_Gcm			((rba_BCL_Cal_Id_t)(3U << rba_BCL_Cal_ID_DEM_OFFSET))
#define rba_BCL_Cal_ID_DEM_Dem1			((rba_BCL_Cal_Id_t)(4U << rba_BCL_Cal_ID_DEM_OFFSET))	/* ISO 18033-2 */
#define rba_BCL_Cal_ID_DEM_Dem2			((rba_BCL_Cal_Id_t)(5U << rba_BCL_Cal_ID_DEM_OFFSET))	/* ISO 18033-2 */
#define rba_BCL_Cal_ID_DEM_Dem3			((rba_BCL_Cal_Id_t)(6U << rba_BCL_Cal_ID_DEM_OFFSET))	/* ISO 18033-2, fixed plain text length */
#define rba_BCL_Cal_ID_DEM_Etm			((rba_BCL_Cal_Id_t)(7U << rba_BCL_Cal_ID_DEM_OFFSET))	/* Encrypt-then-MAC */
#define rba_BCL_Cal_ID_MASK_DEM			((rba_BCL_Cal_Id_t)(7U << rba_BCL_Cal_ID_DEM_OFFSET))



/*
 * Key agreement schemes
 *	Normally, users should directly use a KEM/DEM hybrid scheme
 *	instead of trying to build their own schemes.
 */
#define rba_BCL_Cal_ID_KEAG_OFFSET		(rba_BCL_Cal_ID_DEM_OFFSET + 3U)
#define rba_BCL_Cal_ID_KEAG_Dh			((rba_BCL_Cal_Id_t)(1U << rba_BCL_Cal_ID_KEAG_OFFSET))
#define rba_BCL_Cal_ID_KEAG_EcDh		((rba_BCL_Cal_Id_t)(2U << rba_BCL_Cal_ID_KEAG_OFFSET))
#define rba_BCL_Cal_ID_KEAG_EcKaeg		((rba_BCL_Cal_Id_t)(3U << rba_BCL_Cal_ID_KEAG_OFFSET))	/* BSI TR03111 */
#define rba_BCL_Cal_ID_KEAG_Mqv			((rba_BCL_Cal_Id_t)(4U << rba_BCL_Cal_ID_KEAG_OFFSET))	/* patented */
#define rba_BCL_Cal_ID_KEAG_EcMqv		((rba_BCL_Cal_Id_t)(5U << rba_BCL_Cal_ID_KEAG_OFFSET))	/* patented */
										/* 6,7 not assigned */
#define rba_BCL_Cal_ID_MASK_KEAG		((rba_BCL_Cal_Id_t)(7U << rba_BCL_Cal_ID_KEAG_OFFSET))


/*
 * Key encapsulation mechanisms (KEM)
 */
#define rba_BCL_Cal_ID_KEM_OFFSET			(rba_BCL_Cal_ID_KEAG_OFFSET + 3U)
#define rba_BCL_Cal_ID_KEM_RsaEsPkcs1v1d5	((rba_BCL_Cal_Id_t)(1U << rba_BCL_Cal_ID_KEM_OFFSET))	/* PKCS#1 */
#define rba_BCL_Cal_ID_KEM_RsaEsOaepMgf1	((rba_BCL_Cal_Id_t)(2U << rba_BCL_Cal_ID_KEM_OFFSET))	/* PKCS#1 */
#define rba_BCL_Cal_ID_KEM_RsaKem			((rba_BCL_Cal_Id_t)(3U << rba_BCL_Cal_ID_KEM_OFFSET))	/* ISO 18033-2 */
#define rba_BCL_Cal_ID_KEM_EciesKem			((rba_BCL_Cal_Id_t)(4U << rba_BCL_Cal_ID_KEM_OFFSET))	/* ISO 18033-2 */
#define rba_BCL_Cal_ID_KEM_PsecKem			((rba_BCL_Cal_Id_t)(5U << rba_BCL_Cal_ID_KEM_OFFSET))	/* ISO 18033-2 */
#define rba_BCL_Cal_ID_KEM_AceKem			((rba_BCL_Cal_Id_t)(6U << rba_BCL_Cal_ID_KEM_OFFSET))	/* ISO 18033-2 */
										/* rba_BCL_Cal_ID_KEM_FIRST*7 not assigned */
#define rba_BCL_Cal_ID_MASK_KEM				((rba_BCL_Cal_Id_t)(7U << rba_BCL_Cal_ID_KEM_OFFSET))


/*
 * Digital Signatures
 */
#define rba_BCL_Cal_ID_SIG_OFFSET			(rba_BCL_Cal_ID_KEM_OFFSET + 3U)
#define rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5	((rba_BCL_Cal_Id_t)(1U << rba_BCL_Cal_ID_SIG_OFFSET))
#define rba_BCL_Cal_ID_SIG_RsaSsaPssMgf1	((rba_BCL_Cal_Id_t)(2U << rba_BCL_Cal_ID_SIG_OFFSET))
#define rba_BCL_Cal_ID_SIG_EcDsa			((rba_BCL_Cal_Id_t)(3U << rba_BCL_Cal_ID_SIG_OFFSET))
#define rba_BCL_Cal_ID_SIG_EcGDsa			((rba_BCL_Cal_Id_t)(4U << rba_BCL_Cal_ID_SIG_OFFSET))
												/* 5,6,7 not assigned */
#define rba_BCL_Cal_ID_MASK_SIG				((rba_BCL_Cal_Id_t)(7U << rba_BCL_Cal_ID_SIG_OFFSET))


/*
 * two more bits remaining
 */
#define rba_BCL_Cal_ID_INVALID_OFFSET		(rba_BCL_Cal_ID_SIG_OFFSET + 3U)

#define rba_BCL_Cal_ID_MASK_ALL				(rba_BCL_Cal_ID_MASK_BLKC | rba_BCL_Cal_ID_MASK_HASH |	\
									 rba_BCL_Cal_ID_MASK_NAE | rba_BCL_Cal_ID_MASK_MAC |	\
									 rba_BCL_Cal_ID_MASK_DRBG | rba_BCL_Cal_ID_MASK_DEM |	\
									 rba_BCL_Cal_ID_MASK_KEAG | rba_BCL_Cal_ID_MASK_KEM |	\
									 rba_BCL_Cal_ID_MASK_SIG)

/*! Joker identifier to find any CAL identifier */
#define rba_BCL_Cal_ID_ANY					((rba_BCL_Cal_Id_t)0)

/*! Identifier to be used for invalid identifiers */
#define rba_BCL_Cal_ID_INVALID				((rba_BCL_Cal_Id_t)0)

/*! Mask to find any CAL identifier */
#define rba_BCL_Cal_ID_MASK_ANY				(~rba_BCL_Cal_ID_MASK_ALL)

/*! Mask to find exact matches */
#define rba_BCL_Cal_ID_MASK_EXACT			rba_BCL_Cal_ID_MASK_ALL


/************************************************************
 * Public declarations
 */


#endif /* RBA_BCL_CORE_CAL_ID_H */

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