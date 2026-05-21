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
 * $Name______:rba_BCL_Sig_calsig_ver$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calsig_ver.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL SIG: signature verification.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains all functions of the abstract
 * digital signature (SIG) interface that are not
 * inlined and used for signature verification.
 */
#include "rba_BCL_Sig_calsig.h"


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
 
#define rba_BCL_Sig_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"    

rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyFactoryPrepare(
		/*@out@*/ rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu,
		const rba_BCL_PkC_Cal_PubKey_ut *pubKey_pu,
		const rba_BCL_Cal_Id_t id )
{
	const rba_BCL_Cal_DescrTabEntry_st *entry_ps;


	entry_ps = rba_BCL_Cal_FindDescrTabEntry(
					id,
					rba_BCL_Cal_ID_MASK_EXACT,
					&rba_BCL_Sig_Cal_descrTable_as[0] );

	return rba_BCL_Sig_Cal_VerifyFactory2Prepare( ctx_pu, pubKey_pu, entry_ps );
}


rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyFactoryRun(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu )
{
	return rba_BCL_Sig_Cal_VerifyFactory2Run( ctx_pu);
}


rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyFactory2Prepare(
		/*@out@*/ rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu,
		const rba_BCL_PkC_Cal_PubKey_ut *pubKey_pu,
		const rba_BCL_Cal_DescrTabEntry_st *entry_ps )
{
	rba_BCL_Cal_Id_t underlyingId;
	rba_BCL_Ret_t ret = rba_BCL_ERR_UNSUPPORTED;


	ctx_pu->descr_ps = NULL_PTR;
	if( entry_ps != NULL_PTR )
	{
		/* MISRA RULE 11.4 VIOLATION: cast necessary due to CAL abstraction */
		ctx_pu->descr_ps = (const rba_BCL_Sig_Cal_Descr_st *)(entry_ps->descr_p);
		underlyingId = entry_ps->id & (~rba_BCL_Cal_ID_MASK_SIG);
		ret = ctx_pu->descr_ps->VerifyInitPrepare_pf(
				ctx_pu,
				pubKey_pu,
				underlyingId );
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyFactory2Run(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->VerifyInitRun_pf( ctx_pu);
}


rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyPrepare(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu,
		const size_t hashLen_l,
		const uint8 hash_pau8[],
		const size_t sigLen_l,
		const uint8 sig_pau8[] )
{
	return ctx_pu->descr_ps->VerifyPrepare_pf(
			ctx_pu,
			hashLen_l,
			hash_pau8,
			sigLen_l,
			sig_pau8 );
}


rba_BCL_Ret_t rba_BCL_Sig_Cal_VerifyRun(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->VerifyRun_pf( ctx_pu );
}


boolean rba_BCL_Sig_Cal_VerifyGetResult(
		rba_BCL_Sig_Cal_VerifyCtx_ut *ctx_pu )
{
	return ctx_pu->descr_ps->VerifyGetResult_pf( ctx_pu );
}

#define rba_BCL_Sig_STOP_SEC_CODE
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