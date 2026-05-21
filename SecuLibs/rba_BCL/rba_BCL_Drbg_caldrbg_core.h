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
 * $Name______:rba_BCL_Drbg_caldrbg_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: caldrbg_core.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for DRBGs: core types.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the core types necessary for the cryptography
 * abstraction layer interfaces for deterministic random bit generators
 * (DRBGs).
 * It contains everything that must be known from the underlying
 * primitives to construct a valid descriptor.
 *
 * If you want to use CAL, do not include this file directly.
 * Use drbg/caldrbg.h instead.
 */
#ifndef RBA_BCL_DRBG_CALDRBG_CORE_H
#define RBA_BCL_DRBG_CALDRBG_CORE_H

#include "rba_BCL_Core_cal.h"


/************************************************************
 * Type definitions
 */


/* forward declaration - will be defined in drbg/caldrbg.h */
union rba_BCL_Drbg_Cal_Ctx_u;


typedef
rba_BCL_Ret_t (*rba_BCL_Drbg_Cal_Init_pft)(
		/*@out@*/ union rba_BCL_Drbg_Cal_Ctx_u *ctx_pu,
		const rba_BCL_Cal_Id_t underlyingId );

typedef
rba_BCL_Ret_t (*rba_BCL_Drbg_Cal_Instantiate_pft)(
		union rba_BCL_Drbg_Cal_Ctx_u *ctx_pu,
		const size_t entropyInputLen_l,
		const uint8 entropyInput_pau8[],
		const size_t nonceLen_l,
		const uint8 nonce_pau8[] );

typedef
rba_BCL_Ret_t (*rba_BCL_Drbg_Cal_Reseed_pft)(
		union rba_BCL_Drbg_Cal_Ctx_u *ctx_pu,
	    const size_t entropyInputLen_l,
	    const uint8 entropyInput_pau8[] );

typedef
rba_BCL_Ret_t (*rba_BCL_Drbg_Cal_Generate_pft)(
		union rba_BCL_Drbg_Cal_Ctx_u *ctx_pu,
		const size_t pseudoRandomBytesLen_l,
		/*@out@*/ uint8 pseudoRandomBytes_pau8[] );


typedef
size_t (*rba_BCL_Drbg_Cal_GetStateLen_pft)(
	    const union rba_BCL_Drbg_Cal_Ctx_u *ctx_pu );


typedef
size_t (*rba_BCL_Drbg_Cal_GetMinEntropyInputLen_pft)(
	    const union rba_BCL_Drbg_Cal_Ctx_u *ctx_pu );

typedef
size_t (*rba_BCL_Drbg_Cal_GetMaxEntropyInputLen_pft)(
	    const union rba_BCL_Drbg_Cal_Ctx_u *ctx_pu );


/*!
 * \brief CAL interface descriptor type for DRBGs.
 *
 * Interface descriptor for cryptography abstraction layer for deterministic
 * random bit generators, i.e., the set of methods and attributes that are
 * the same for a given CAL DRBG class.
 *
 * It shall be constructed in a way such that a cast from
 * this type to #rba_BCL_Cal_Descr_st is always valid.
 */
typedef struct rba_BCL_Drbg_Cal_Descr_s
{
	const rba_BCL_Cal_Descr_st				genDescr_s;
	const rba_BCL_Drbg_Cal_Init_pft			Init_pf;		/*!< Pointer to Init function. May be #NULL_PTR */
	const rba_BCL_Drbg_Cal_Instantiate_pft	Instantiate_pf;	/*!< Pointer to Instantiate function */
	const rba_BCL_Drbg_Cal_Reseed_pft		Reseed_pf;		/*!< Pointer to Reseed function. May be #NULL_PTR */
	const rba_BCL_Drbg_Cal_Generate_pft		Generate_pf;	/*!< Pointer to Generate function */
	const rba_BCL_Drbg_Cal_GetStateLen_pft				GetStateLen_pf;
	const rba_BCL_Drbg_Cal_GetMinEntropyInputLen_pft	GetMinEntropyInputLen_pf;
	const rba_BCL_Drbg_Cal_GetMaxEntropyInputLen_pft	GetMaxEntropyInputLen_pf;
} rba_BCL_Drbg_Cal_Descr_st;


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Maximum of all minimum entropy input lengths
 *
 * This definition can be used to get the maximum of all minimum entropy
 * input lengths (in bytes) over all configured DRBGs.
 *
 * Important: The actual computation will be carried out through inclusion of
 *   all underlying header files in drbg/caldrbg.h. Thus, you have to include
 *   drbg/caldrbg.h instead of drbg/caldrbg_core.h directly.
 */
#define rba_BCL_Drbg_Cal_MAX_MIN_ENTROPYINPUT_LEN	0


/************************************************************
 * Public declarations
 */


#endif /* RBA_BCL_DRBG_CALDRBG_CORE_H */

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
 *   rba_BCL source Code, fist version
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/