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
 * $Name______:rba_BCL_Core_div$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: div.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Integer division functions.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH,
 *         <robert.szerwinski@bosch.com>
 *
 * Helper functions to compute integer divisions in
 * different rounding modes at pre-processing time.
 *
 * Do not include this file directly, use core/common.h
 * instead.
 */
#ifndef	RBA_BCL_CORE_DIV_H
#define	RBA_BCL_CORE_DIV_H


/*!
 * \brief Divide two unsigned values and round towards infinity.
 *	\param[in] a	Dividend.
 *	\param[in] b	Divisor.
 *	\return		\a a divided by \a b rounded towards inf.
 *
 * Return \a a divided by \a b rounded towards (plus) 
 * infinity.
 *
 * \note This macro will evaluate \a a or \a b
 *   \b twice. Thus, \a a and \a b should be constants and
 *   not expressions.
 */
#define rba_BCL_Core_DIVRI_U(a,b)	( ((a) + ((b) - 1U)) /(b))


/*!
 * \brief Divide two unsigned values and round towards zero.
 *	\param[in] a	Dividend.
 *	\param[in] b	Divisor.
 *	\return		\a a divided by \a b rounded towards zero.
 *
 * Return \a a divided by \a b rounded towards
 * zero.
 *
 * \note This macro will evaluate \a a or \a b
 *   \b twice. Thus, \a a and \a b should be constants and
 *   not expressions.
 */
#define rba_BCL_Core_DIVRZ_U(a,b)	( (a)/(b) )



#endif /* RBA_BCL_CORE_DIV_H */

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
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/