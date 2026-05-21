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
 * $Name______:rba_BCL_Mac_calmac$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calmac.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL MAC
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains all functions of the abstract
 * message authentication code (MAC) interface that are not
 * inlined.
 *
 * Currently, only two kinds of MACs are supported:
 * HMAC, and ISO variations of CBCMAC.
 * Furthermore, MACs are expected to use the abstract interface
 * of the underlying primitive.
 *
 * However, the public interface works for the generic case.
 */
#include "rba_BCL_Mac_calmac.h"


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

#define rba_BCL_Mac_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  
 
const
rba_BCL_Cal_DescrTabEntry_st rba_BCL_Mac_Cal_descrTable_as[] =
{
	/*
	 * HMAC based on CAL Hash
	 */
#if (rba_BCL_CONFIG_Mac_WITH_HmacCalv00 == 1)
#  if( rba_BCL_CONFIG_Hash_WITH_Ripemd128 == 1)
		{ rba_BCL_Cal_ID_MAC_Hmac | rba_BCL_Cal_ID_HASH_Ripemd128, &rba_BCL_Mac_HmacCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1)
		{ rba_BCL_Cal_ID_MAC_Hmac | rba_BCL_Cal_ID_HASH_Ripemd160, &rba_BCL_Mac_HmacCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1)
		{ rba_BCL_Cal_ID_MAC_Hmac | rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Mac_HmacCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1)
		{ rba_BCL_Cal_ID_MAC_Hmac | rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Mac_HmacCalv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1)
		{ rba_BCL_Cal_ID_MAC_Hmac | rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Mac_HmacCalv00_calDescr_s.genDescr_s },
#  endif
#endif

		/*
		 * CMAC based on CAL Blkc
		 */
#if (rba_BCL_CONFIG_Mac_WITH_CmacCalv00 == 1)
#  if( rba_BCL_CONFIG_Blkc_WITH_Aes128 == 1)
		{ rba_BCL_Cal_ID_MAC_Cmac | rba_BCL_Cal_ID_BLKC_Aes128, &rba_BCL_Mac_CmacCalv00_calDescr_s.genDescr_s },
#  endif
#endif

		/*
		 * OMAC based on CAL Blkc
		 */
#if (rba_BCL_CONFIG_Mac_WITH_OmacCalv00 == 1)
#  if( rba_BCL_CONFIG_Blkc_WITH_Aes128 == 1)
		{ rba_BCL_Cal_ID_MAC_Omac | rba_BCL_Cal_ID_BLKC_Aes128, &rba_BCL_Mac_OmacCalv00_calDescr_s.genDescr_s },
#  endif
#endif


		{ rba_BCL_Cal_ID_INVALID, NULL_PTR }	/* terminator */
};

#define rba_BCL_Mac_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  

#define rba_BCL_Mac_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  

rba_BCL_Ret_t rba_BCL_Mac_Cal_Factory(
		/*@out@*/ rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id )
{
	const rba_BCL_Cal_DescrTabEntry_st *entry_ps;


	entry_ps = rba_BCL_Cal_FindDescrTabEntry(
					id,
					rba_BCL_Cal_ID_MASK_EXACT,
					&rba_BCL_Mac_Cal_descrTable_as[0] );

	return rba_BCL_Mac_Cal_Factory2( ctx_pu, entry_ps );
}

rba_BCL_Ret_t rba_BCL_Mac_Cal_Factory2(
		/*@out@*/ rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps )
{
	rba_BCL_Cal_Id_t underlyingId;
	rba_BCL_Ret_t ret = rba_BCL_ERR_UNSUPPORTED;


	ctx_pu->descr_ps = NULL_PTR;
	if( entry_ps != NULL_PTR )
	{
		/* MISRA RULE 11.4 VIOLATION: cast necessary due to CAL abstraction */
		ctx_pu->descr_ps = (const rba_BCL_Mac_Cal_Descr_st *)(entry_ps->descr_p);
		underlyingId = entry_ps->id & (~rba_BCL_Cal_ID_MASK_MAC);
		ret = ctx_pu->descr_ps->Init_pf( ctx_pu, underlyingId );
	}

	return ret;
}


size_t rba_BCL_Mac_Cal_GetTagLen(
		const rba_BCL_Mac_Cal_Ctx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->GetTagLen_pf( ctx_pu );
}

size_t rba_BCL_Mac_Cal_GetBlockLen(
		const rba_BCL_Mac_Cal_Ctx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->GetBlockLen_pf( ctx_pu );
}

size_t rba_BCL_Mac_Cal_GetKeyLen(
		const rba_BCL_Mac_Cal_Ctx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->GetKeyLen_pf( ctx_pu );
}

#define rba_BCL_Mac_STOP_SEC_CODE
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
 * $
 **********************************************************************************************************************
</BASDKey>
*/