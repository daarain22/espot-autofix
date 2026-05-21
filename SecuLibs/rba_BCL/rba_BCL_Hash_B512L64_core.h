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
 * $Name______:rba_BCL_Hash_B512L64_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: B512L64_core.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Core of common parts for B512L64 family.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *	   <robert.szerwinski@de.bosch.com>
 * 
 * This header file contains the declaration of all functions
 * that are common for all hash functions that have a 512 bit
 * block length and 64 bit length tag, such as RIPEMD,
 * SHA1 and SHA2.
 *
 * Furthermore, it only shows the types and interfaces that
 * need to be accessible from public interfaces.
 */
#ifndef RBA_BCL_HASH_B512L64_CORE_H
#define RBA_BCL_HASH_B512L64_CORE_H

#include "rba_BCL_Core_core.h"


/************************************************************
 * Type definitions
 */
#if (rba_BCL_CONFIG_Hash_WITH_CAL == 1)
	/* forward declaration */
	struct rba_BCL_Hash_Cal_Descr_s;
#endif

/*!
 * \brief Abstract context type for B512L64-family.
 *
 * Abstract context type for all hash functions that are
 * share a 512 bit block length and a 64 bit length tag.
 *
 * All context types that shall be usable by rba_BCL_Hash_B512L64_*()
 * must be compatible to this abstract context in the following
 * sense: a cast from the other context type to this type
 * must always be valid.
 *
 * DO NOT instantiate a structure of this type.
 */
typedef struct rba_BCL_Hash_B512L64_AbstractCtx_s
{
#if (rba_BCL_CONFIG_Hash_WITH_CAL == 1)
	const struct rba_BCL_Hash_Cal_Descr_s *descr_ps;
#endif /* (rba_BCL_CONFIG_Hash_WITH_CAL == 1) */

	/*! Number of already processed bytes
	 *  in big endian word order, host byte order.
	 *
	 *  If any overflow happens within an rba_BCL_Hash_B512L64_Update()
	 *  call, set totalLen_au32[0] to 0xffffffff
	 *  to signalise it.
	 */
	uint32 totalLen_au32[2];

	/*! Message buffer */
	uint32 msgBuf_au32[16];

	/* instantiations can add extra state here */
} rba_BCL_Hash_B512L64_AbstractCtx_st;

/*!
 * \brief Abstract compression function type.
 * 	\param[in,out] ctx_ps		Pointer to context.
 * 	\param[in] input_pau32		Block to compress.
 *
 * Internal compression function, processing the block at
 * \a input_pau32 and mixing it into the hash state contained
 * in the context at \a ctx_ps.
 * The input shall be in big endian byte order.
 *
 * \a input_pau32 may be an alias to &ctx_ps->msgBuf_au32[0].
 */
typedef void (*rba_BCL_Hash_B512L64_Compress_pft)(
		rba_BCL_Hash_B512L64_AbstractCtx_st *ctx_ps,
		const uint32 input_pau32[] );


/*!
 * \brief Descriptor for B512L64 family
 *
 * This descriptor structure shall encapsulate
 * all information of a given B512L64 instantiation
 * needed to use the abtract functions.
 */
typedef struct rba_BCL_Hash_B512L64_Descr_s
{
	rba_BCL_Hash_B512L64_Compress_pft Compress_pf;	/*!< Pointer to compression function. */
	boolean endianLittle_b;					/*!< Set to #TRUE if using little endian
 												 byte and word order. */
	uint8 digestLen_u8;						/*!< Digest length of hash function */
	uint8 stateLen_u8;						/*!< Size of internal hash state */
	/* uint8 blockLen_u8 is always 64 */
} rba_BCL_Hash_B512L64_Descr_st;


/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */


#endif /* RBA_BCL_HASH_B512L64_CORE_H */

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