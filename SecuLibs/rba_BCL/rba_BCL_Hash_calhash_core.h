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
 * $Name______:rba_BCL_Hash_calhash_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calhash_core.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for hash functions: core types.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the core types necessary for the
 * cryptography abstraction layer interfaces for hash functions.
 * It contains everything that must be known from the underlying
 * primitives to construct a valid descriptor.
 *
 * If you want to use CAL, do not include this file directly.
 * Use hash/calhash.h instead.
 */
#ifndef RBA_BCL_HASH_CALHASH_CORE_H
#define RBA_BCL_HASH_CALHASH_CORE_H

#include "rba_BCL_Core_cal.h"
#include "rba_BCL_Hash_B512L64_core.h"


/************************************************************
 * Type definitions
 */


/* forward declaration - will be defined in hash/calhash.h */
union rba_BCL_Hash_Cal_Ctx_u;



typedef
void (*rba_BCL_Hash_Cal_Start_pft)(
		union rba_BCL_Hash_Cal_Ctx_u *ctx_pu );

typedef
rba_BCL_Ret_t (*rba_BCL_Hash_Cal_Finish_pft)(
		union rba_BCL_Hash_Cal_Ctx_u *ctx_pu,
		const size_t digestLen_l,
	    /*@out@*/ uint8 digest_pau8[] );


/*!
 * \brief CAL interface descriptor type for hash functions.
 *
 * Interface descriptor for cryptography abstraction layer
 * for hash functions, i.e.,
 * the set of methods and attributes that are
 * the same for a given CAL hash function class.
 *
 * It shall be constructed in a way such that a cast from
 * this type to rba_BCL_Cal_Descr_st is always valid.
 */
typedef struct rba_BCL_Hash_Cal_Descr_s
{
	const rba_BCL_Cal_Descr_st				genDescr_s;			/*!< Generic descriptor */
	const rba_BCL_Hash_Cal_Start_pft		Start_pf;			/*!< Pointer to Start function */
	const rba_BCL_Hash_Cal_Finish_pft		Finish_pf;			/*!< Pointer to Finish function */
	const rba_BCL_Hash_B512L64_Descr_st		*descrB512L64_ps;	/*!< Pointer to B512L64 descriptor */
} rba_BCL_Hash_Cal_Descr_st;


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Maximum digest length
 *
 * This definition can be used to get the maximum digest
 * length (in bytes) of all configured hash functions.
 *
 * Important: The actual computation will be carried out
 *   through inclusion of all underlying header files in
 *   hash/calhash.h. Thus, you have to include hash/calhash.h
 *   instead of hash/calhash_core.h directly.
 */
#define rba_BCL_Hash_Cal_MAX_DIGEST_LEN	0


/*!
 * \brief Maximum block length
 *
 * This definition can be used to get the maximum block
 * length (in bytes) of all configured hash functions.
 *
 * Important: The actual computation will be carried out
 *   through inclusion of all underlying header files in
 *   hash/calhash.h. Thus, you have to include hash/calhash.h
 *   instead of hash/calhash_core.h directly.
 */
#define rba_BCL_Hash_Cal_MAX_BLOCK_LEN	0


/*!
 * \brief Maximum state length
 *
 * This definition can be used to get the maximum internal
 * state length (in bytes) of all configured hash functions.
 *
 * Important: The actual computation will be carried out
 *   through inclusion of all underlying header files in
 *   hash/calhash.h. Thus, you have to include hash/calhash.h
 *   instead of hash/calhash_core.h directly.
 */
#define rba_BCL_Hash_Cal_MAX_STATE_LEN	0


/************************************************************
 * Public declarations
 */


#endif /* RBA_BCL_HASH_CALHASH_CORE_H */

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