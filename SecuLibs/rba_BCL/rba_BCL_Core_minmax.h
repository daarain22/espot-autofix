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
 * $Name______:rba_BCL_Core_minmax$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: minmax.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Minimum/maximum functions.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH,
 *         <robert.szerwinski@bosch.com>
 *
 * Helper functions to compute the minimum/maximum
 * at pre-processing time.
 *
 * Do not include this file directly, use core/common.h
 * instead.
 */
#ifndef	RBA_BCL_CORE_MINMAX_H
#define	RBA_BCL_CORE_MINMAX_H
 

/*!
 * \brief Return minimum of two values.
 *	\param[in] a	First value.
 *	\param[in] b	Second value.
 *	\return		The minimum of both inputs.
 *
 * Return the minimum of the given values \a a and \a b.
 *
 * \note This macro will evaluate \a a or \a b
 *   \b twice. Thus, \a a and \a b should be constants and
 *   not expressions.
 */
#define rba_BCL_Core_MIN(a,b)	(((a) < (b))? (a) : (b))


/*!
 * \brief Return minimum of two values.
 *	\param[in] a	First value.
 *	\param[in] b	Second value.
 *	\return		The maximum of both inputs.
 *
 * Return the maximum of the given values \a a and \a b.
 *
 * \note This macro will evaluate \a a or \a b
 *   \b twice. Thus, \a a and \a b should be constants and
 *   not expressions.
 */
#define rba_BCL_Core_MAX(a,b)	(((a) > (b))? (a) : (b))



#endif /* RBA_BCL_CORE_MINMAX_H */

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