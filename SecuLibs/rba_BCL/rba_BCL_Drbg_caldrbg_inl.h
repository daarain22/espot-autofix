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
 * $Name______:rba_BCL_Drbg_caldrbg_inl$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: caldrbg_inl.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for DRBGs: inline functions.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains the inline functions of the public CAL for
 * deterministic random bit generator interface.
 *
 * Do not include this file directly, use drbg/caldrbg.h
 * instead.
 */
#ifndef RBA_BCL_DRBG_CALDRBG_INL_H
#define RBA_BCL_DRBG_CALDRBG_INL_H


/************************************************************
 * Public implementation
 */

LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Drbg_Cal_Instantiate(
		/*@out@*/ rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
		const size_t entropyInputLen_l,
		const uint8 entropyInput_pau8[],
		const size_t nonceLen_l,
		const uint8 nonce_pau8[] )
{
	return ctx_pu->descr_ps->Instantiate_pf(
			ctx_pu,
			entropyInputLen_l, entropyInput_pau8,
			nonceLen_l, nonce_pau8 );
}


LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Drbg_Cal_Reseed(
		rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
	    const size_t entropyInputLen_l,
	    const uint8 entropyInput_pau8[] )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_UNSUPPORTED;


	if( ctx_pu->descr_ps->Reseed_pf != NULL_PTR)
	{
		ret = ctx_pu->descr_ps->Reseed_pf(
				ctx_pu,
				entropyInputLen_l, entropyInput_pau8 );
	}

	return ret;
}


LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Drbg_Cal_Generate(
		rba_BCL_Drbg_Cal_Ctx_ut *ctx_pu,
		const size_t pseudoRandomBytesLen_l,
		/*@out@*/ uint8 pseudoRandomBytes_pau8[] )
{
	return ctx_pu->descr_ps->Generate_pf(
			ctx_pu,
			pseudoRandomBytesLen_l,
			pseudoRandomBytes_pau8 );
}


#endif /* RBA_BCL_DRBG_CALDRBG_INL_H */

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
