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
 * $Name______:rba_BCL_Core_bool$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: bool.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Auxiliary macros for boolean handling.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH,
 *         <robert.szerwinski@bosch.com>
 *
 * Helper functions to do arithmetic on boolean values in a clean and readable
 * way. We take into account that the type boolean may be different to what most
 * compilers expect boolean values to be (int).
 *
 * Do not include this file directly, use core/common.h instead.
 */
#ifndef	RBA_BCL_CORE_BOOL_H
#define	RBA_BCL_CORE_BOOL_H


/*!
 * \brief Set #boolean value to boolean expression.
 *	\param[out] x_b		Result variable (of type #boolean).
 *	\param[in] expr		Boolean expression.
 *
 * Compute the result of the boolean expression \a expr and set the resulting
 * value to the variable \a x_b of type #boolean.
 */
#define rba_BCL_Core_BOOL_SET(x_b, expr)											\
	do {																	\
		(x_b) = (boolean)(expr);												\
	} while(FALSE)


/*!
 * \brief Compute logical-and of #boolean value and boolean expression in-place.
 *	\param[in,out] x_b	First input and result variable (of type #boolean)
 *	\param[in] expr		Boolean expression.
 *
 * Compute the result of logical-and of \a x_b and boolean expression \a expr
 * and store it in \a x_b.
 */
#define rba_BCL_Core_BOOL_ANDP(x_b, expr)											\
	do {																	\
		(x_b) = (boolean)((x_b) && (expr));									\
	} while(FALSE)


/*!
 * \brief Compute logical-or of #boolean value and boolean expression in-place.
 *	\param[in,out] x_b	First input and result variable (of type #boolean)
 *	\param[in] expr		Boolean expression.
 *
 * Compute the result of logical-or of \a x_b and boolean expression \a expr
 * and store it in \a x_b.
 */
#define rba_BCL_Core_BOOL_ORP(x_b, expr)											\
	do {																	\
		(x_b) = (boolean)((x_b) || (expr));									\
	} while(FALSE)



#endif /* RBA_BCL_CORE_BOOL_H */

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