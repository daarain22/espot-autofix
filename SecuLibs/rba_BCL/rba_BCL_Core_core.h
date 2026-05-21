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
 * $Name______:rba_BCL_Core_core$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: core.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Commonly used BCL core declarations. 
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This header file includes types and constants that are
 * generally useful for all public header files.
 * Thus, all BCL public header files shall include this file.
 *
 * BCL modules likely want to include core/common.h instead,
 * which will in turn include this file.
 */
#ifndef	RBA_BCL_CORE_CORE_H
#define	RBA_BCL_CORE_CORE_H

#include "rba_BCL_Core_autoconf.h"
#include "rba_BCL_Core_types.h"
#include "rba_BCL_Core_ret.h"
#include "rba_BCL_Core_compiler.h"


/************************************************************
 * Type definitions
 */

/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Macro to annotate unused parameters.
 * 	\param[in] param	Name of parameter.
 *
 * Use this macro to annotate unused parameters. Parameters that are not
 * annotated in this way may result in compiler warnings.
 * Part of core/core.h instead of core/common.h to be able to use it in inline
 * functions.
 *
 * The macro needs to be placed after the declaration of variables in the
 * offending function. E.g.:
 * 		int dummy(int x, int z)
 * 		{
 * 			int y;
 * 			rba_BCL_Core_PARAM_UNUSED(z);
 *
 * 			y = (x+1);
 * 			return y;
 * 		}
 */
#define rba_BCL_Core_PARAM_UNUSED(param)	(void)(param)


/************************************************************
 * Public declarations
 */

/************************************************************
 * Inline functions
 */


#endif /* RBA_BCL_CORE_CORE_H */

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