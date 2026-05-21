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
 * $Name______:rba_BCL_Blkc_calblkc_inl$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calblkc_inl.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for block ciphers: inline functions.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains the inline functions of
 * the public CAL block cipher interface.
 *
 * Do not include this file directly, use blkc/calblkc.h
 * instead.
 */
#ifndef RBA_BCL_BLKC_CALBLKC_INL_H
#define RBA_BCL_BLKC_CALBLKC_INL_H


/************************************************************
 * Public implementation
 */

LOCAL_INLINE
void rba_BCL_Blkc_Cal_KeySchedule(
		rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const uint8 key_pau8[] )
{
	ctx_pu->descr_ps->KeySchedule_pf(
			ctx_pu,
			key_pau8 );
}

LOCAL_INLINE
void rba_BCL_Blkc_Cal_Encrypt(
		rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const uint8 plain_pau8[],
		uint8 cipher_pau8[] )
{
	ctx_pu->descr_ps->Encrypt_pf(
			ctx_pu,
			plain_pau8,
			cipher_pau8 );
}


#if (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1)

LOCAL_INLINE
void rba_BCL_Blkc_Cal_Decrypt(
		rba_BCL_Blkc_Cal_Ctx_ut *ctx_pu,
		const uint8 cipher_pau8[],
		uint8 plain_pau8[] )
{
	ctx_pu->descr_ps->Decrypt_pf(
			ctx_pu,
			cipher_pau8,
			plain_pau8 );
}

#endif /* (rba_BCL_CONFIG_Blkc_WITH_DECRYPTION == 1) */


#endif /* RBA_BCL_BLKC_CALBLKC_INL_H */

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
 *   Source Code version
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