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
 * $Name______:rba_BCL_Core_common$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: common.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Commonly used BCL core declarations for modules.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This header file includes a number of generally useful
 * header files that are part of core, for instance standard
 * types, assertion macros, endianess handling, etc.
 *
 * All BCL modules likely want to include this file.
 * Public header files shall include core/core.h directly
 * instead.
 */
#ifndef	RBA_BCL_CORE_COMMON_H
#define	RBA_BCL_CORE_COMMON_H

#include "rba_BCL_Core_core.h"

#include "rba_BCL_Core_bitops.h"
#include "rba_BCL_Core_endian.h"
#include "rba_BCL_Core_minmax.h"
#include "rba_BCL_Core_div.h"
#include "rba_BCL_Core_bool.h"


/************************************************************
 * Type definitions
 */

/************************************************************
 * C preprocessor definitions
 */

/************************************************************
 * Public declarations
 */

/************************************************************
 * Inline functions
 */


#endif /* RBA_BCL_CORE_COMMON_H */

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
 * AR40.3.0.0; 0     21.06.2013 SW84FE
 *   reqorked file by rba_BCL generator version 2.5.0-3
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/