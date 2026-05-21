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
 * $Name______:rba_BCL_Sig_Pkcs1v1d5Calv00$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/




































































































































/*****************************************************************
 * $Id: 17116c8fcc2b36fdbb40f96be84db17949a664a1 $
 * This file is auto-generated. DO NOT EDIT!
 */
/*!
 * \file
 * \brief RSASSA-PKCS1-v1_5: common parts for signature verification
 * 				and generation.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This file includes all common parts of source of signature algorithm
 * RSASSA-PKCS1-v1_5, based on CAL Hash. See the other source files for details.
 */
#include "rba_BCL_Sig_Pkcs1v1d5Calv00.h"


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

#if (rba_BCL_CONFIG_Sig_WITH_CAL == 1)

#define rba_BCL_Sig_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"   

const rba_BCL_Sig_Cal_Descr_st rba_BCL_Sig_Pkcs1v1d5Calv00_calDescr_s =
{
	rba_BCL_Cal_MAKE_CAL_DESCR_S((uint8)0x00U,sizeof(rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyCtx_st), "RSASSA-PKCS1-v1_5[00]" ),
#if (rba_BCL_CONFIG_Sig_WITH_CAL_VERIFY == 1)
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Sig_Cal_VerifyInitPrepare_pft)&rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyInitPrepare,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Sig_Cal_VerifyInitRun_pft)&rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyInitRun,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Sig_Cal_VerifyPrepare_pft)&rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyPrepare,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Sig_Cal_VerifyRun_pft)&rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyRun,
	/* MISRA RULE 11.1 VIOLATION: cast necessary due to CAL abstraction */
	(rba_BCL_Sig_Cal_VerifyGetResult_pft)&rba_BCL_Sig_Pkcs1v1d5Calv00_VerifyGetResult,
#endif /* (rba_BCL_CONFIG_Sig_WITH_CAL_VERIFY == 1) */
};

#define rba_BCL_Sig_STOP_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h"   

#endif /* (rba_BCL_CONFIG_Sig_WITH_CAL == 1) */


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