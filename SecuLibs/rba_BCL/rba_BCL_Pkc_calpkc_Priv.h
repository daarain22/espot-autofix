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
 * $Name______:rba_BCL_Pkc_calpkc_Priv$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calpkc_Priv.h 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL for public key crypto: private key handling.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This header file contains the declarations for all functions of the abstract
 * public key cryptography interface that are applicable to private keys.
 *
 * Currently, abstractions are provided for private key types, and functions to
 * convert from a raw format.
 */
#ifndef RBA_BCL_PKC_CALPKC_PRIV_H
#define RBA_BCL_PKC_CALPKC_PRIV_H

#include "rba_BCL_Pkc_calpkc_core.h"
#if (rba_BCL_CONFIG_PkC_WITH_Rsa_PRIV == 1)
#  include "rba_BCL_Pkc_Rsa_Priv.h"
#endif



/************************************************************
 * Type definitions
 */

/*!
 * \brief CAL PkC: abstract type for private keys.
 *
 * This union encapsulates all possible (configured) private key types.
 *
 * All low-level private key types are required to be compatible, i.e., it shall
 * be valid to cast any private key into a #rba_BCL_PkC_Cal_KeyType_et.
 */
typedef union rba_BCL_PkC_Cal_PrivKey_u
{
	rba_BCL_PkC_Cal_KeyType_et keyType_e;		/*!< Key type, shall be a private key */

#if (rba_BCL_CONFIG_PkC_WITH_Rsa_PRIV == 1)
	rba_BCL_PkC_Rsa_PrivKey_ut rsa_u;
#endif
} rba_BCL_PkC_Cal_PrivKey_ut;



/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */

#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h" 
 
/*!
 * \brief Construct abstract private key from raw stream.
 * 	\param[in] rawKeyLen_l	Length of buffer at \a rawKey_pau8 in bytes.
 * 	\param[in] rawKey_pau8	Pointer to raw key.
 * 	\param[out] privKey_pu	Pointer to target private key.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INVALID	Error: Encoding invalid or unsupported.
 * 	\return #rba_BCL_ERR_BUFSIZE	Error: encoded numbers too big.
 *
 * Parse the raw key at \a rawKey_pau8, having length \a rawKeyLen_l, and
 * convert to abstract private key at \a privKey_pu.
 *
 * The raw key format is as follows: the first byte encodes the key type,
 * cf. #rba_BCL_PkC_Cal_KeyType_et. All remaining bytes encode the key. This encoding
 * depends on the key type.
 *
 * The following private key formats are currently supported; however, actual
 * availability depends on configuration:
 * 	- #rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV, for format cf. rba_BCL_PkC_Rsa_PrivKeyFromRawKey().
 * 	- #rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV, for format cf. rba_BCL_PkC_Rsa_PrivKeyFromRawKey().
 *
 * Return codes are as follows:
 * 	- If #rba_BCL_RET_OK is returned, the operation has been successful and the private
 * 	  key may be used.
 * 	- If #rba_BCL_ERR_INVALID is returned, the encoding is invalid or unsupported.
 * 	 The private key at \a privKey_pu is invalid.
 * 	- If #rba_BCL_ERR_BUFSIZE is returned, at least one of the encoded octet strings
 * 	  is to large to be represented by the currently configured MPI size. The
 * 	  private key at \a privKey_pu is invalid.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_Cal_PrivKeyFromRawKey(
		const size_t rawKeyLen_l,
		const uint8 rawKey_pau8[],
		rba_BCL_PkC_Cal_PrivKey_ut *privKey_pu );

#define rba_BCL_PkC_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"		

/************************************************************
 * Inline functions
 */


#endif /* RBA_BCL_PKC_CALPKC_PRIV_H */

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