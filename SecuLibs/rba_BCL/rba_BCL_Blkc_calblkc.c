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
 * $Name______:rba_BCL_Blkc_calblkc$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calblkc.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL block cipher
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains all functions of the abstract
 * block cipher interface that are not inlined.
 */
#include "rba_BCL_Blkc_calblkc.h"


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

#define rba_BCL_Blkc_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  
 
const
rba_BCL_Cal_DescrTabEntry_st rba_BCL_Blkc_Cal_descrTable_as[] =
{
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v00 == 1)
		{ rba_BCL_Cal_ID_BLKC_Aes128, &rba_BCL_Blkc_Aes128v00_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v01 == 1)
		{ rba_BCL_Cal_ID_BLKC_Aes128, &rba_BCL_Blkc_Aes128v01_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v10 == 1)
		{ rba_BCL_Cal_ID_BLKC_Aes128, &rba_BCL_Blkc_Aes128v10_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v11 == 1)
		{ rba_BCL_Cal_ID_BLKC_Aes128, &rba_BCL_Blkc_Aes128v11_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v20 == 1)
		{ rba_BCL_Cal_ID_BLKC_Aes128, &rba_BCL_Blkc_Aes128v20_calDescr_s.genDescr_s },
#endif
#if (rba_BCL_CONFIG_Blkc_WITH_Aes128v21 == 1)
		{ rba_BCL_Cal_ID_BLKC_Aes128, &rba_BCL_Blkc_Aes128v21_calDescr_s.genDescr_s },
#endif

		{ rba_BCL_Cal_ID_INVALID, NULL_PTR }	/* terminator */
};

#define rba_BCL_Blkc_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"  

#define rba_BCL_Blkc_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  

rba_BCL_Ret_t rba_BCL_Blkc_Cal_Factory(
		/*@out@*/ rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_Id_t id )
{
	const rba_BCL_Cal_DescrTabEntry_st *entry_ps;

	entry_ps = rba_BCL_Cal_FindDescrTabEntry(
					id,
					rba_BCL_Cal_ID_MASK_EXACT,
					&rba_BCL_Blkc_Cal_descrTable_as[0] );
	return rba_BCL_Blkc_Cal_Factory2( ctx_pu, entry_ps );
}

rba_BCL_Ret_t rba_BCL_Blkc_Cal_Factory2(
		/*@out@*/ rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_UNSUPPORTED;


	ctx_pu->descr_ps = NULL_PTR;
	if( entry_ps != NULL_PTR )
	{
		/* MISRA RULE 11.4 VIOLATION: cast necessary due to CAL abstraction */
		ctx_pu->descr_ps = (const rba_BCL_Blkc_Cal_Descr_st *)(entry_ps->descr_p);
		if( ctx_pu->descr_ps->Init_pf != NULL_PTR )
		{
			ctx_pu->descr_ps->Init_pf( ctx_pu );
		}
		ret = rba_BCL_RET_OK;
	}

	return ret;
}

size_t rba_BCL_Blkc_Cal_GetBlockLen(
		const rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu )
{
	return (size_t)(ctx_pu->descr_ps->blockLen_u8);
}

size_t rba_BCL_Blkc_Cal_GetKeyLen(
		const rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu )
{
	return (size_t)(ctx_pu->descr_ps->keyLen_u8);
}

#define rba_BCL_Blkc_STOP_SEC_CODE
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
