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
 * $Name______:rba_BCL_Core_ret$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: ret.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief BCL return codes.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *		   <robert.szerwinski@bosch.com>
 *
 * This header file defines a common return type for BCL functions, and
 * associates return values with it.
 *
 * Do not include this file directly, use core/common.h instead.
 */
#ifndef RBA_BCL_CORE_RET_H
#define RBA_BCL_CORE_RET_H


/************************************************************
 * Type definitions
 */

/*!
 * \brief BCL return values.
 *
 * This enumeration contains all return values that may be returned by a given
 * BCL function.
 * In particular, a return value of #rba_BCL_RET_OK signals success.
 */
typedef enum rba_BCL_Ret_e
{
	/*! No error, success */
	rba_BCL_RET_OK = 0,

	/*! Test passed successfully */
	rba_BCL_RET_TST_PASS = 1,
	/*! Test failure */
	rba_BCL_RET_TST_FAIL = 2,

	/*! Generic error */
	rba_BCL_ERR = 3,
	/*! Internal (build-time) error */
	rba_BCL_ERR_INT = 4,

	/*! Invalid padding */
	rba_BCL_ERR_PADDING = 6,
	/*! Error in TLV data stream */
	rba_BCL_ERR_TLV = 7,

	/*! Invalid (insufficient) buffer size */
	rba_BCL_ERR_BUFSIZE = 10,

	/*! Invalid state for given function */
	rba_BCL_ERR_STATE = 11,

	/*! Key too short */
	rba_BCL_ERR_KEY_LEN = 14,
	/*! Tag length too small */
	rba_BCL_ERR_TAG_LEN = 15,
	/*! Entropy input too small, or invalid value */
	rba_BCL_ERR_ENTROPYINPUT = 16,

	/*! Unsupported function/mechanism/parameter */
	rba_BCL_ERR_UNSUPPORTED = 17,
	/*! Invalid parameter */
	rba_BCL_ERR_INVALID = 18,
	/*! end of stream */
	rba_BCL_ERR_EOF = 19,
	/*! PLL configuration failed */
	rba_BCL_ERR_PLL = 20,
	/*! Input too long, or input length mismatch */
	rba_BCL_ERR_INPUT_LEN = 21,

	/*! MAC comparison/signature verification failed */
	rba_BCL_ERR_VERIFICATION_FAIL = 22,

	/*! DRBG entropy is exhausted. A re-seed or re-initialisation is needed. */
	rba_BCL_ERR_ENTROPY_EXHAUST = 23,

	/*! Slicing support: need to call run function again */
	rba_BCL_RET_AGAIN = 24,

	/*! RSA-OAEP: incorrect encoding */
	rba_BCL_ERR_ENCODING = 25
} rba_BCL_Ret_t;


/************************************************************
 * C preprocessor definitions
 */

/************************************************************
 * Public declarations
 */

/************************************************************
 * Inline functions
 */



#endif /* RBA_BCL_CORE_RET_H */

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