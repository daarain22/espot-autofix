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
 * $Name______:rba_BCL_Core_cal$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: cal.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief CAL: common functionality
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains the implementation of all
 * functions and that are common across all modules
 * and need not be public.
 */
#include "rba_BCL_Core_cal.h"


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

#define rba_BCL_Core_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"

const rba_BCL_Cal_DescrTabEntry_st * rba_BCL_Cal_FindDescrTabEntry(
		const rba_BCL_Cal_Id_t id,
		const rba_BCL_Cal_Id_t mask,
		const rba_BCL_Cal_DescrTabEntry_st *startEntry_ps )
{
	const rba_BCL_Cal_DescrTabEntry_st *entry_ps = startEntry_ps;
	const rba_BCL_Cal_DescrTabEntry_st *result_ps = NULL_PTR;


	while( entry_ps->descr_p != NULL_PTR )
	{
		if( id == (entry_ps->id & mask))
		{
			result_ps = entry_ps;
			break;
		}
		entry_ps++;
	}

	return result_ps;
}

#define rba_BCL_Core_STOP_SEC_CODE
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
