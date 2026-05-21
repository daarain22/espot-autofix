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
 * $Name______:rba_BCL_Mac_CmacCalv00_inl$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/







































































































































/****************************************************************
 * $Id: 91a7543550c3f3870a225482099b45525ebbff90 $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief Inline functions for CMAC.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH 
 *	   <robert.szerwinski@de.bosch.com>
 *
 * Inline functions for CMAC. These are mainly wrappers
 * for routines that are shared with the generic CBCMAC
 * facility.
 *
 * Do not use this file directly, include "mac/CmacCalv00.h"
 * instead.
 */
#ifndef RBA_BCL_MAC_CmacCalv00_INL_H
#define RBA_BCL_MAC_CmacCalv00_INL_H


LOCAL_INLINE
void rba_BCL_Mac_CmacCalv00_Start(
		rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
		/*@unused@*/ const size_t totalInputLen_l )
{
	rba_BCL_Mac_CbcmacCal_Start( &ctx_ps->cbcmacCtx_s, totalInputLen_l );
}

LOCAL_INLINE
void rba_BCL_Mac_CmacCalv00_Update(
	    rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps,
	    const size_t inputLen_l,
	    const uint8 input_pau8[] )
{
	rba_BCL_Mac_CbcmacCal_Update( &ctx_ps->cbcmacCtx_s, inputLen_l, input_pau8 );
}

LOCAL_INLINE
size_t rba_BCL_Mac_CmacCalv00_GetTagLen(
	    const rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps )
{
	return rba_BCL_Mac_CbcmacCal_GetTagLen( &ctx_ps->cbcmacCtx_s );
}

LOCAL_INLINE
size_t rba_BCL_Mac_CmacCalv00_GetBlockLen(
	    const rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps )
{
	return rba_BCL_Mac_CbcmacCal_GetBlockLen( &ctx_ps->cbcmacCtx_s );
}

LOCAL_INLINE
size_t rba_BCL_Mac_CmacCalv00_GetKeyLen(
	    const rba_BCL_Mac_CmacCalv00_Ctx_st *ctx_ps )
{
	return rba_BCL_Mac_CbcmacCal_GetKeyLen( &ctx_ps->cbcmacCtx_s );
}


#endif /* RBA_BCL_MAC_CmacCalv00_INL_H */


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
