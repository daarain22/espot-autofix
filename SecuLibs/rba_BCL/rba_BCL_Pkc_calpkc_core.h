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
 * $Name______:rba_BCL_Pkc_calpkc_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: calpkc_core.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief CAL PKC: core header
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains the all functions of the abstract Public key
 * interface that have to be known by non-abstract modules and have thus to be
 * separated from pkc/calpkc_(Priv|Pub).h.
 *
 * Do NOT include this file directly, use pkc/calpkc_Pub.h or pkc/calpkc_Priv.h
 * instead.
 */
#ifndef RBA_BCL_PKC_CALPKC_CORE_H
#define RBA_BCL_PKC_CALPKC_CORE_H

#include "rba_BCL_Core_cal.h"


/************************************************************
 * Type definitions
 */

/*!
 * \brief Asymmetric key types.
 *
 * This enumeration lists all available asymmetric key types, to be used in all
 * CAL interfaces that need key abstraction.
 */
typedef enum rba_BCL_PkC_Cal_KeyType_e
{
	rba_BCL_PkC_Cal_KEYTYPE_INVALID		= 0x00,		/*!< Key invalid */

	/* RSA keys, cf. PKCS#1 v2.1, sect. 3 */
	rba_BCL_PkC_Cal_KEYTYPE_RSA_PUB		= 0xa1,		/*!< RSA public key (n,e) */
	rba_BCL_PkC_Cal_KEYTYPE_RSA_PRIV	= 0xa2,		/*!< RSA private key (n,d) */
	rba_BCL_PkC_Cal_KEYTYPE_RSA_CRTPRIV	= 0xa3		/*!< RSA private key (p,q,dP,dQ,qInv) */
} rba_BCL_PkC_Cal_KeyType_et;


/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Public declarations
 */


/************************************************************
 * Inline functions
 */


#endif /* RBA_BCL_PKC_CALPKC_CORE_H */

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