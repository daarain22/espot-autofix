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
 * $Name______:rba_BCL_Pkc_calpkc_Priv$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calpkc_Priv.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for public key crypto: private key handling.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains all functions of the public key cryptography
 * abstraction interface that are applicable to private keys.
 */
#include "rba_BCL_Pkc_calpkc_Priv.h"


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

#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"	 
 
rba_BCL_Ret_t rba_BCL_PkC_Cal_PrivKeyFromRawKey(
		const size_t rawKeyLen_l,
		const uint8 rawKey_pau8[],
		rba_BCL_PkC_Cal_PrivKey_ut *privKey_pu )
{
	rba_BCL_Ret_t ret = rba_BCL_ERR_INVALID;


	if( rawKeyLen_l > 1)
	{
		switch( rawKey_pau8[0] )
		{
#if (rba_BCL_CONFIG_PkC_WITH_Rsa_PRIV == 1)
		/*
		 * rba_BCL_PkC_Rsa_PrivKeyFromRawKey() will return error if
		 * key type is not supported.
		 */
		case rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV:
		case rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV:
		{
			ret = rba_BCL_PkC_Rsa_PrivKeyFromRawKey(
					rawKeyLen_l,
					&rawKey_pau8[0],
					&privKey_pu->rsa_u );
			break;
		}
#endif
		default:
		{
			/* nothing to be done: already rba_BCL_ERR_INVALID */
			break;
		}
		}
	}

	return ret;
}

#define rba_BCL_PkC_STOP_SEC_CODE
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