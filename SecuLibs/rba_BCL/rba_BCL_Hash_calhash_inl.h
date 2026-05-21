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
 * $Name______:rba_BCL_Hash_calhash_inl$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calhash_inl.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for hash functions: inline functions.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains the inline functions of
 * the public CAL hash function interface.
 *
 * Do not include this file directly, use hash/calhash.h
 * instead.
 */
#ifndef RBA_BCL_HASH_CALHASH_INL_H
#define RBA_BCL_HASH_CALHASH_INL_H


/************************************************************
 * Public implementation
 */

LOCAL_INLINE
void rba_BCL_Hash_Cal_Start(
	    /*@unique@*/ /*@out@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu )
{
	ctx_pu->descr_ps->Start_pf(
			ctx_pu );
}

LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Hash_Cal_Finish(
	    /*@unique@*/ rba_BCL_Hash_Cal_Ctx_ut *ctx_pu,
	    const size_t digestLen_l,
	    /*@out@*/ uint8 digest_pau8[] )
{
	return ctx_pu->descr_ps->Finish_pf(
				ctx_pu,
				digestLen_l,
				digest_pau8 );
}


#endif /* RBA_BCL_HASH_CALHASH_INL_H */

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