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
 * $Name______:rba_BCL_Pkc_MontyMULv0x$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: MontyMULv0x.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Montgomery-multiplication, common parts for variant 0x.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * Modular multiplication and exponentiation routines, based on a code-segment
 * optimised variant of Montgomery multiplication, and auxiliary helper
 * routines (variant v0x).
 */
#include "rba_BCL_Pkc_MontyMULv0x.h"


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

rba_BCL_Ret_t rba_BCL_PkC_MontyMULv0x_InitModulusCtx(
		/*@partial@*/ rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		const uint16 mMax_u16,
		const size_t modulusLen_l,
		const uint8 modulus_pau8[],
		rba_BCL_PkC_Mpi_Limb_t mpiBuf_paL[] )
{
	const rba_BCL_PkC_Mpi_Limb_t msb2Mask_L = (3U << (rba_BCL_PkC_Mpi_BITS_PER_LIMB-2));
				/* selects the first two MSBs in a limb */
	uint16 n_u16, m_u16;
	rba_BCL_Ret_t ret;


	/* compute MPI backing pointers */
	modulusCtx_ps->mpiN_paL  = &mpiBuf_paL[0];
	modulusCtx_ps->mpiRR_paL = &mpiBuf_paL[mMax_u16];

	/* convert modulus, allowing full-size wrt. allocation */
	ret = rba_BCL_PkC_Mpi_FromOS(
			mMax_u16,
			modulusLen_l, modulus_pau8,
			modulusCtx_ps->mpiN_paL );
	if( rba_BCL_RET_OK == ret )
	{
		n_u16 = rba_BCL_PkC_Mpi_GetLenLimbs( mMax_u16, modulusCtx_ps->mpiN_paL );

		/* Arithmetic size: additional limb if one of the two MSBs in N is set.
		 *	For boundary cases, this may be larger than allocation and result
		 *	in an error.
		 */
		m_u16 = n_u16;
		if( 0U != (modulusCtx_ps->mpiN_paL[n_u16 - 1U] & msb2Mask_L))
		{
			m_u16++;
			if( m_u16 > mMax_u16)
			{
				ret = rba_BCL_ERR_INPUT_LEN;
			}
		}

		modulusCtx_ps->m_u16 = m_u16;
		modulusCtx_ps->n_u16 = n_u16;
	}

	return ret;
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