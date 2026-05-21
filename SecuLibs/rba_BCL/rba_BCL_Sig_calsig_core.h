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
 * $Name______:rba_BCL_Sig_calsig_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calsig_core.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL Sig: core types.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 * 	   <robert.szerwinski@bosch.com>
 *
 * Header file containing the core types necessary for the
 * cryptography abstraction layer interfaces for digital
 * signatures (SIG).
 * It contains everything that must be known from the underlying
 * primitives to construct a valid descriptor.
 *
 * If you want to use CAL, do not include this file directly.
 * Use sig/calsig.h instead.
 */
#ifndef RBA_BCL_SIG_CALSIG_CORE_H
#define RBA_BCL_SIG_CALSIG_CORE_H

#include "rba_BCL_Core_cal.h"
#include "rba_BCL_Pkc_calpkc_Pub.h"


/************************************************************
 * Type definitions
 */


/* forward declaration - will be defined in sig/calsig.h */
union rba_BCL_Sig_Cal_VerifyCtx_u;


typedef
rba_BCL_Ret_t (*rba_BCL_Sig_Cal_VerifyInitPrepare_pft)(
		/*@out@*/ union rba_BCL_Sig_Cal_VerifyCtx_u *ctx_pu,
		const rba_BCL_PkC_Cal_PubKey_ut *pubKey_pu,
		const rba_BCL_Cal_Id_t hashId );

typedef
rba_BCL_Ret_t (*rba_BCL_Sig_Cal_VerifyInitRun_pft)(
		union rba_BCL_Sig_Cal_VerifyCtx_u *ctx_pu );

typedef
rba_BCL_Ret_t (*rba_BCL_Sig_Cal_VerifyPrepare_pft)(
		union rba_BCL_Sig_Cal_VerifyCtx_u *ctx_pu,
		const size_t hashLen_l,
		const uint8 hash_pau8[],
		const size_t sigLen_l,
		const uint8 sig_pau8[] );

typedef
rba_BCL_Ret_t (*rba_BCL_Sig_Cal_VerifyRun_pft)(
		union rba_BCL_Sig_Cal_VerifyCtx_u *ctx_pu );

typedef
boolean (*rba_BCL_Sig_Cal_VerifyGetResult_pft)(
		union rba_BCL_Sig_Cal_VerifyCtx_u *ctx_pu );



/*!
 * \brief CAL interface descriptor type for signatures.
 *
 * Interface descriptor for cryptography abstraction layer
 * for digital signatures, i.e.,
 * the set of methods and attributes that are
 * the same for a given CAL SIG function class.
 *
 * It shall be constructed in a way such that a cast from
 * this type to rba_BCL_Cal_Descr_st is always valid.
 */
typedef struct rba_BCL_Sig_Cal_Descr_s
{
	/* FIXME: generic descriptor assumes sizeof(ctx) to be stored.
	 * 	we cannot differentiate between VerifyCtx and GenerateCtx
	 *  here...
	 */
	const rba_BCL_Cal_Descr_st				genDescr_s;			/*!< Generic descriptor */
#if (rba_BCL_CONFIG_Sig_WITH_CAL_VERIFY == 1)
	const rba_BCL_Sig_Cal_VerifyInitPrepare_pft	VerifyInitPrepare_pf;		/*!< Pointer to VerifyInitPrepare function */
	const rba_BCL_Sig_Cal_VerifyInitRun_pft	VerifyInitRun_pf;		/*!< Pointer to VerifyInitRun function */
	const rba_BCL_Sig_Cal_VerifyPrepare_pft	VerifyPrepare_pf;	/*!< Pointer to VerifyPrepare function */
	const rba_BCL_Sig_Cal_VerifyRun_pft		VerifyRun_pf;		/*!< Pointer to VerifyRun function */
	const rba_BCL_Sig_Cal_VerifyGetResult_pft	VerifyGetResult_pf;
														/*!< Pointer to VerifyGetResult function */
#endif /* (rba_BCL_CONFIG_Sig_WITH_CAL_VERIFY == 1) */
} rba_BCL_Sig_Cal_Descr_st;


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Maximum signature length
 *
 * This definition can be used to get the maximum signature
 * length (in bytes) of all configured signature algorithms.
 *
 * Important: The actual computation will be carried out
 *   through inclusion of all underlying header files in
 *   sig/calsig.h. Thus, you have to include sig/calsig.h
 *   instead of sig/calsig_core.h directly.
 */
#define rba_BCL_Sig_Cal_MAX_SIGNATURE_LEN	0



/************************************************************
 * Public declarations
 */


#endif /* RBA_BCL_SIG_CALSIG_CORE_H */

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
