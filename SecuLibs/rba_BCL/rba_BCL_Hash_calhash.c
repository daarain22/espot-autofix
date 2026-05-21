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
 * $Name______:rba_BCL_Hash_calhash$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calhash.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL hash
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains all functions of the abstract
 * hash function interface that are not inlined.
 *
 * Currently, only hash functions based on B512L64 are
 * supported. However, the public interface works for
 * the generic case.
 */
#include "rba_BCL_Hash_calhash.h"
#include "rba_BCL_Core_common.h"
#include "rba_BCL_Hash_B512L64.h"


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

#define rba_BCL_Hash_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  
 
const
rba_BCL_Cal_DescrTabEntry_st rba_BCL_Hash_Cal_descrTable_as[] =
{
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd128v00 == 1)
		{ rba_BCL_Cal_ID_HASH_Ripemd128, &rba_BCL_Hash_Ripemd128v00_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd128v10 == 1)
		{ rba_BCL_Cal_ID_HASH_Ripemd128, &rba_BCL_Hash_Ripemd128v10_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd128v20 == 1)
		{ rba_BCL_Cal_ID_HASH_Ripemd128, &rba_BCL_Hash_Ripemd128v20_calDescr_s.genDescr_s },
#endif

#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v00 == 1)
		{ rba_BCL_Cal_ID_HASH_Ripemd160, &rba_BCL_Hash_Ripemd160v00_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v10 == 1)
		{ rba_BCL_Cal_ID_HASH_Ripemd160, &rba_BCL_Hash_Ripemd160v10_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_Ripemd160v20 == 1)
		{ rba_BCL_Cal_ID_HASH_Ripemd160, &rba_BCL_Hash_Ripemd160v20_calDescr_s.genDescr_s },
#endif

#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v00 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Hash_ShaOne160v00_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v01 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Hash_ShaOne160v01_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v10 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Hash_ShaOne160v10_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v11 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Hash_ShaOne160v11_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v20 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Hash_ShaOne160v20_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaOne160v21 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Hash_ShaOne160v21_calDescr_s.genDescr_s },
#endif

#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v00 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Hash_ShaTwo224v00_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v01 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Hash_ShaTwo224v01_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v10 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Hash_ShaTwo224v10_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v11 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Hash_ShaTwo224v11_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v20 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Hash_ShaTwo224v20_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo224v21 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Hash_ShaTwo224v21_calDescr_s.genDescr_s },
#endif

#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v00 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Hash_ShaTwo256v00_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v01 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Hash_ShaTwo256v01_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v10 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Hash_ShaTwo256v10_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v11 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Hash_ShaTwo256v11_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v20 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Hash_ShaTwo256v20_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Hash_WITH_ShaTwo256v21 == 1)
		{ rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Hash_ShaTwo256v21_calDescr_s.genDescr_s },
#endif


		{ rba_BCL_Cal_ID_INVALID, NULL_PTR }	/* terminator */
};

#define rba_BCL_Hash_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  

#define rba_BCL_Hash_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  

rba_BCL_Ret_t rba_BCL_Hash_Cal_Factory(
		/*@out@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id )
{
	const rba_BCL_Cal_DescrTabEntry_st *entry_ps;

	entry_ps = rba_BCL_Cal_FindDescrTabEntry(
					id,
					rba_BCL_Cal_ID_MASK_EXACT,
					&rba_BCL_Hash_Cal_descrTable_as[0] );
	return rba_BCL_Hash_Cal_Factory2( ctx_pu, entry_ps );
}

rba_BCL_Ret_t rba_BCL_Hash_Cal_Factory2(
		/*@out@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_UNSUPPORTED;


	ctx_pu->descr_ps = NULL_PTR;
	if( entry_ps != NULL_PTR )
	{
		/* MISRA RULE 11.4 VIOLATION: cast necessary due to CAL abstraction */
		ctx_pu->descr_ps = (const rba_BCL_Hash_Cal_Descr_st *)(entry_ps->descr_p);
		ret = rba_BCL_RET_OK;
	}

	return ret;
}


void rba_BCL_Hash_Cal_Update(
	    /*@unique@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu,
	    const size_t inputLen_l,
	    const uint8 input_pau8[] )
{
	/* MISRA RULE 11.4 VIOLATION: cast necessary due to B512L64 abstraction */
	rba_BCL_Hash_B512L64_Update(
					(rba_BCL_Hash_B512L64_AbstractCtx_st*)ctx_pu,
					inputLen_l,
					input_pau8,
					ctx_pu->descr_ps->descrB512L64_ps );
}


size_t rba_BCL_Hash_Cal_GetDigestLen(
		const rba_BCL_Hash_Cal_Ctx_ut *ctx_pu )
{
	return (size_t)(ctx_pu->descr_ps->descrB512L64_ps->digestLen_u8);
}

size_t rba_BCL_Hash_Cal_GetBlockLen(
		/*@unused@*/ const rba_BCL_Hash_Cal_Ctx_ut *ctx_pu )
{
	rba_BCL_Core_PARAM_UNUSED(ctx_pu);	/* constant for all current instances */


	return (size_t)64U;
}

size_t rba_BCL_Hash_Cal_GetStateLen(
		const rba_BCL_Hash_Cal_Ctx_ut *ctx_pu )
{
	return (size_t)(ctx_pu->descr_ps->descrB512L64_ps->stateLen_u8);
}

size_t rba_BCL_Hash_Cal_GetMinPaddingLen(
		/*@unused@*/ const rba_BCL_Hash_Cal_Ctx_ut *ctx_pu )
{
	rba_BCL_Core_PARAM_UNUSED(ctx_pu);	/* constant for all current instances */


	return (size_t)9U;
}

#define rba_BCL_Hash_STOP_SEC_CODE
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
 * AR40.3.0.0; 0     20.06.2013 SW84FE
 *   adapted file created with new rba_BCL generator 2.5.0 Pre3
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/