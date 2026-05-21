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
 * $Name______:rba_BCL_Drbg_caldrbg$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: caldrbg.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Cryptography abstraction layer for DRBGs.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains all functions of the abstract interface for
 * deterministic random bit generators (DRBGs) that are not inlined.
 *
 * The functions and parameters are named with respect to the notation used in:
 *	- NIST Special Publication 800-90 (SP800-90): Recommendation for
 *		Random Number Generation Using Deterministic Random Bit Generators.
 *		Revised version, March 2007.
 */
#include "rba_BCL_Drbg_caldrbg.h"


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

#define rba_BCL_Drbg_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"   
 
const
rba_BCL_Cal_DescrTabEntry_st rba_BCL_Drbg_Cal_descrTable_as[] =
{
	/*
	 * NIST SP800-90 rba_BCL_Hash_DRBG, based on CAL Hash
	 */
#if (rba_BCL_CONFIG_Drbg_WITH_Sp800d90HashCalv00 == 1)
/* currently no tests available for RIPEMD-128 -- deactivated here */
#  if( rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1)
	{ rba_BCL_Cal_ID_DRBG_Sp800d90Hash | rba_BCL_Cal_ID_HASH_Ripemd160, &rba_BCL_Drbg_Sp800d90HashCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1)
	{ rba_BCL_Cal_ID_DRBG_Sp800d90Hash | rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Drbg_Sp800d90HashCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1)
	{ rba_BCL_Cal_ID_DRBG_Sp800d90Hash | rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Drbg_Sp800d90HashCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1)
	{ rba_BCL_Cal_ID_DRBG_Sp800d90Hash | rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Drbg_Sp800d90HashCalv00_calDescr_s.genDescr_s },
#  endif
#endif


	/*
	 * BSI AIS20 E.4 (Blkc-OFB) DRBG, based on CAL Blkc
	 */
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20BlkcCalv00 == 1)
#  if( rba_BCL_CONFIG_Blkc_WITH_Aes128 == 1)
	{ rba_BCL_Cal_ID_DRBG_Ais20Blkc | rba_BCL_Cal_ID_BLKC_Aes128, &rba_BCL_Drbg_Ais20BlkcCalv00_calDescr_s.genDescr_s },
#  endif
#endif


	/*
	 * BSI AIS20 E.5 (Hash) DRBG, based on CAL Hash
	 */
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20HashCalv00 == 1)
/* currently no tests available for RIPEMD-128 -- deactivated here */
#  if( rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1)
	{ rba_BCL_Cal_ID_DRBG_Ais20Hash | rba_BCL_Cal_ID_HASH_Ripemd160, &rba_BCL_Drbg_Ais20HashCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1)
	{ rba_BCL_Cal_ID_DRBG_Ais20Hash | rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Drbg_Ais20HashCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1)
	{ rba_BCL_Cal_ID_DRBG_Ais20Hash | rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Drbg_Ais20HashCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1)
	{ rba_BCL_Cal_ID_DRBG_Ais20Hash | rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Drbg_Ais20HashCalv00_calDescr_s.genDescr_s },
#  endif
#endif


	/*
	 * AIS20 LCG64
	 */
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v00 == 1)
	{ rba_BCL_Cal_ID_DRBG_Ais20Lcg64, &rba_BCL_Drbg_Ais20Lcg64v00_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v10 == 1)
	{ rba_BCL_Cal_ID_DRBG_Ais20Lcg64, &rba_BCL_Drbg_Ais20Lcg64v10_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lcg64v11 == 1)
	{ rba_BCL_Cal_ID_DRBG_Ais20Lcg64, &rba_BCL_Drbg_Ais20Lcg64v11_calDescr_s.genDescr_s },
#endif

	/*
	 * AIS20 LFSR64
	 */
#if (rba_BCL_CONFIG_Drbg_WITH_Ais20Lfsr64v00 == 1)
	{ rba_BCL_Cal_ID_DRBG_Ais20Lfsr64, &rba_BCL_Drbg_Ais20Lfsr64v00_calDescr_s.genDescr_s },
#endif

	{ rba_BCL_Cal_ID_INVALID, NULL_PTR }	/* terminator */
};

#define rba_BCL_Drbg_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  

#define rba_BCL_Drbg_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"    

rba_BCL_Ret_t rba_BCL_Drbg_Cal_Factory(
		/*@out@*/ rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id )
{
	const rba_BCL_Cal_DescrTabEntry_st *entry_ps;


	entry_ps = rba_BCL_Cal_FindDescrTabEntry(
					id,
					rba_BCL_Cal_ID_MASK_EXACT,
					&rba_BCL_Drbg_Cal_descrTable_as[0] );

	return rba_BCL_Drbg_Cal_Factory2( ctx_pu, entry_ps );
}


rba_BCL_Ret_t rba_BCL_Drbg_Cal_Factory2(
		/*@out@*/ rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps )
{
	rba_BCL_Cal_Id_t underlyingId;
 	rba_BCL_Ret_t ret = rba_BCL_ERR_UNSUPPORTED;


	ctx_pu->descr_ps = NULL_PTR;
	if( entry_ps != NULL_PTR )
	{
		/* MISRA RULE 11.4 VIOLATION: cast necessary due to CAL abstraction */
		ctx_pu->descr_ps = (const rba_BCL_Drbg_Cal_Descr_st *)(entry_ps->descr_p);
		underlyingId = entry_ps->id & (~rba_BCL_Cal_ID_MASK_DRBG);
		if( ctx_pu->descr_ps->Init_pf != NULL_PTR)
		{
			ret = ctx_pu->descr_ps->Init_pf( ctx_pu, underlyingId );
		}
		else
		{
			/* check that no underlying ID has been provided
			 * if we don't have an Init function
			 */
			if( underlyingId == rba_BCL_Cal_ID_INVALID)
			{
				ret = rba_BCL_RET_OK;
			}
		}
 	}

	return ret;
}


size_t rba_BCL_Drbg_Cal_GetStateLen(
		const rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->GetStateLen_pf( ctx_pu );
}


size_t rba_BCL_Drbg_Cal_GetMinEntropyInputLen(
		const rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->GetMinEntropyInputLen_pf( ctx_pu );
}


size_t rba_BCL_Drbg_Cal_GetMaxEntropyInputLen(
		const rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->GetMaxEntropyInputLen_pf( ctx_pu );
}

boolean rba_BCL_Drbg_Cal_HasReseed(
		const rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu )
{
	/* Explicit cast needed here for compilers that assume boolean is int */
	return (boolean)(ctx_pu->descr_ps->Reseed_pf != NULL_PTR);
}

#define rba_BCL_Drbg_STOP_SEC_CODE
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
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
