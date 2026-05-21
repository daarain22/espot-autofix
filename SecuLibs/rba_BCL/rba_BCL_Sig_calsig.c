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
 * $Name______:rba_BCL_Sig_calsig$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calsig.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL SIG: common parts.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains all functions of the abstract
 * digital signature (SIG) interface that are not
 * inlined and common for signature generation and signature
 * verification.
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

#define rba_BCL_Sig_START_SEC_CONST_32
#include "rba_BCL_Core_MemMap.h" 
 
const
rba_BCL_Cal_DescrTabEntry_st rba_BCL_Sig_Cal_descrTable_as[] =
{
	/*
	 * RSASSA-PSS based on CAL Hash
	 */
#if (rba_BCL_CONFIG_Sig_WITH_PssMgf1Calv00 == 1)
#  if( rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1)
		{ rba_BCL_Cal_ID_SIG_RsaSsaPssMgf1 | rba_BCL_Cal_ID_HASH_Ripemd160, &rba_BCL_Sig_PssMgf1Calv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1)
		{ rba_BCL_Cal_ID_SIG_RsaSsaPssMgf1 | rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Sig_PssMgf1Calv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1)
		{ rba_BCL_Cal_ID_SIG_RsaSsaPssMgf1 | rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Sig_PssMgf1Calv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1)
		{ rba_BCL_Cal_ID_SIG_RsaSsaPssMgf1 | rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Sig_PssMgf1Calv00_calDescr_s.genDescr_s },
#  endif
#endif

	/*
	 * RSASSA-PKCS1-v1_5 based on CAL Hash
	 */
#if (rba_BCL_CONFIG_Sig_WITH_Pkcs1v1d5Calv00 == 1)
#  if( rba_BCL_CONFIG_Hash_WITH_Ripemd160 == 1)
		{ rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 | rba_BCL_Cal_ID_HASH_Ripemd160, &rba_BCL_Sig_Pkcs1v1d5Calv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaOne160 == 1)
		{ rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 | rba_BCL_Cal_ID_HASH_ShaOne160, &rba_BCL_Sig_Pkcs1v1d5Calv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo224 == 1)
		{ rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 | rba_BCL_Cal_ID_HASH_ShaTwo224, &rba_BCL_Sig_Pkcs1v1d5Calv00_calDescr_s.genDescr_s },
#  endif
#  if( rba_BCL_CONFIG_Hash_WITH_ShaTwo256 == 1)
		{ rba_BCL_Cal_ID_SIG_RsaSsaPkcs1v1d5 | rba_BCL_Cal_ID_HASH_ShaTwo256, &rba_BCL_Sig_Pkcs1v1d5Calv00_calDescr_s.genDescr_s },
#  endif
#endif

		{ rba_BCL_Cal_ID_INVALID, NULL_PTR }	/* terminator */
};

#define rba_BCL_Sig_STOP_SEC_CONST_32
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