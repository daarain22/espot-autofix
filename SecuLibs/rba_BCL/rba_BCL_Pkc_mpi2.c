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
 * $Name______:rba_BCL_Pkc_mpi2$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: mpi2.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Multi-precision arithmetic: auxiliary routines 2.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains a number of auxiliary routines common to most
 * Montgomery-based multiplication and exponentiation routines.
 */
#include "rba_BCL_Pkc_mpi.h"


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

rba_BCL_PkC_Mpi_Limb_t rba_BCL_PkC_Mpi_InvNegModR(
		const rba_BCL_PkC_Mpi_Limb_t a_L )
{
	rba_BCL_PkC_Mpi_Limb_t u_L, r_L;
	rba_BCL_PkC_Mpi_Limb_t mask_L;


	u_L = a_L;
	r_L = 1U;
	for( mask_L = 2U; mask_L != 0U; mask_L <<= 1)
	{
		u_L >>= 1;
		if((u_L & 1U) != 0U)
		{
			u_L += a_L;
			r_L += mask_L;
		}
	}

	return (~r_L)+1U;	/* -r_L */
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