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
 * $Name______:rba_BCL_Mac_calmac_inl$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calmac_inl.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for MACs: inline functions.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains the inline functions of
 * the public CAL for message authentication code (MAC)
 * interface.
 *
 * Do not include this file directly, use mac/calmac.h
 * instead.
 */
#ifndef RBA_BCL_MAC_CALMAC_INL_H
#define RBA_BCL_MAC_CALMAC_INL_H


/************************************************************
 * Public implementation
 */

LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Mac_Cal_SetupKey(
		rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
		const size_t keyLen_l,
		const uint8 key_pau8[] )
{
	return ctx_pu->descr_ps->SetupKey_pf(
			ctx_pu,
			keyLen_l,
			key_pau8 );
}


LOCAL_INLINE
void rba_BCL_Mac_Cal_Start(
	    rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
	    const size_t totalInputLen_l )
{
	ctx_pu->descr_ps->Start_pf(
			ctx_pu,
			totalInputLen_l );
}


LOCAL_INLINE
void rba_BCL_Mac_Cal_Update(
	    /*@unique@*/ rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
	    const size_t inputLen_l,
	    const uint8 input_pau8[] )
{
	ctx_pu->descr_ps->Update_pf(
			ctx_pu,
			inputLen_l,
			input_pau8 );
}


LOCAL_INLINE
rba_BCL_Ret_t rba_BCL_Mac_Cal_Finish(
	    rba_BCL_Mac_Cal_Ctx_ut *ctx_pu,
	    const size_t tagLen_l,
	    uint8 tag_pau8[],
	    const boolean generateNotVerify_b )
{
	return ctx_pu->descr_ps->Finish_pf(
			ctx_pu,
			tagLen_l,
			tag_pau8,
			generateNotVerify_b );
}


#endif /* RBA_BCL_MAC_CALMAC_INL_H */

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
