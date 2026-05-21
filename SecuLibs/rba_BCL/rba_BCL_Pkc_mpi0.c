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
 * $Name______:rba_BCL_Pkc_mpi0$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: mpi0.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Multi-precision arithmetic: core routines 0.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This source file contains a number of basic routines to manipulate
 * multi-precision integers (MPIs).
 * The used format is quite simple: each MPI is stored as an array of limbs,
 * as unsigned, least-significant limb first (index 0).
 * Limbs are of type #rba_BCL_PkC_Mpi_Limb_t, and the number of limbs is encoded as an
 * #uint16.
 */
#include "rba_BCL_Pkc_mpi.h"
#include "rba_BCL_Pkc_spi_asm.h"
#include "rba_BCL_Core_common.h"
#if (rba_BCL_CONFIG_MISC_WITH_LOG == 1)
#  include "rba_BCL_Pkc_mpi_log.h"
#endif /* (rba_BCL_CONFIG_MISC_WITH_LOG == 1) */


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

void rba_BCL_PkC_Mpi_FromMpi(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] )
{
	uint16 i;


	for( i = 0U; i < limbs_u16; i++ )
	{
		mpiDst_paL[i] = mpiSrc_paL[i];
	}
}


void rba_BCL_PkC_Mpi_FromU8(
		const uint16 limbs_u16,
		const uint8 src_u8,
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] )
{
	uint16 i;


	mpiDst_paL[0] = src_u8;
	for( i=1U; i < limbs_u16; i++)
	{
		mpiDst_paL[i] = 0U;
	}
}


uint16 rba_BCL_PkC_Mpi_GetLenBits(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[] )
{
	size_t i, numBits_l;
	rba_BCL_PkC_Mpi_Limb_t mask_L;


	/* find first limb that is != 0 */
	i = ((size_t)limbs_u16 - 1U);
	while( (i > 0U) && (mpiSrc_paL[i] == 0U))
	{
		i--;
	}
	numBits_l = (i * (size_t)rba_BCL_PkC_Mpi_BITS_PER_LIMB);

	/* add number of leading zero bits */
	mask_L = ~((rba_BCL_PkC_Mpi_Limb_t)0U);
	while( (mpiSrc_paL[i] & mask_L) != 0U)
	{
		mask_L <<= 1;
		numBits_l++;
	}


	return ((uint16)numBits_l);
}


uint16 rba_BCL_PkC_Mpi_GetLen(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[] )
{
	return rba_BCL_Core_DIVRI_U(
					rba_BCL_PkC_Mpi_GetLenBits(limbs_u16, mpiSrc_paL), (uint16)8U );
}


uint16 rba_BCL_PkC_Mpi_GetLenLimbs(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[] )
{
	uint16 numBits_u16;


	numBits_u16 = rba_BCL_PkC_Mpi_GetLenBits(limbs_u16, mpiSrc_paL);
	return rba_BCL_Core_DIVRI_U( numBits_u16, (uint16)rba_BCL_PkC_Mpi_BITS_PER_LIMB);
}


int rba_BCL_PkC_Mpi_Compare(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiA_paL[],
		const rba_BCL_PkC_Mpi_Limb_t mpiB_paL[] )
{
	int result;		/* equal and FALSE */
	int lt, ht;		/* boolean */
	uint16 i;


	result = 0;
	for( i = limbs_u16; i > 0U; i-- )
	{
		lt = (int)(mpiA_paL[i-1] < mpiB_paL[i-1]);
		ht = (int)(mpiA_paL[i-1] > mpiB_paL[i-1]);
		result = ((int)(!result) * (ht-lt)) + result;
	}

	return result;
}


int rba_BCL_PkC_Mpi_CompareU8(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiA_paL[],
		const uint8 b_u8 )
{
	int result;		/* equal and FALSE */
	int lt, ht;		/* boolean */
	uint16 i;


	result = 0;

	/* compare all but least-significant limbs with zero */
	for( i = 1U; i < limbs_u16; i++ )
	{
		result |= (int)(mpiA_paL[i] > (rba_BCL_PkC_Mpi_Limb_t)0);
	}
	/* compare least-significant limb w/ B */
	lt = (int)(mpiA_paL[0] < (rba_BCL_PkC_Mpi_Limb_t)b_u8);
	ht = (int)(mpiA_paL[0] > (rba_BCL_PkC_Mpi_Limb_t)b_u8);
	result = ((int)(!result) * (ht-lt)) + result;


	return result;
}


rba_BCL_PkC_Mpi_Limb_t rba_BCL_PkC_Mpi_Subtract(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiM_paL[],
		const rba_BCL_PkC_Mpi_Limb_t mpiS_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiD_paL[] )
{
	rba_BCL_PkC_Mpi_Limb_t regM_L, regS_L, regD_L;
	uint16 i;
	rba_BCL_PkC_Spi_PREPARE();


	regM_L = mpiM_paL[0];
	regS_L = mpiS_paL[0];
	rba_BCL_PkC_Spi_SUB(regM_L, regS_L, regD_L);
	mpiD_paL[0] = regD_L;
	for( i=1; i < limbs_u16; i++)
	{
		regM_L = mpiM_paL[i];
		regS_L = mpiS_paL[i];
		rba_BCL_PkC_Spi_SUBC(regM_L, regS_L, regD_L);
		mpiD_paL[i] = regD_L;
	}
	rba_BCL_PkC_Spi_CARRY(regD_L);

	return regD_L;
}


rba_BCL_PkC_Mpi_Limb_t rba_BCL_PkC_Mpi_ShiftLeft1(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] )
{
	rba_BCL_PkC_Mpi_Limb_t regSrc_L, regDst_L;
	uint16 i;
	rba_BCL_PkC_Spi_PREPARE();


	regSrc_L = mpiSrc_paL[0];
	rba_BCL_PkC_Spi_LSL(regSrc_L, regDst_L);
	mpiDst_paL[0] = regDst_L;
	for( i=1; i < limbs_u16; i++)
	{
		regSrc_L = mpiSrc_paL[i];
		rba_BCL_PkC_Spi_LSLC(regSrc_L, regDst_L);
		mpiDst_paL[i] = regDst_L;
	}
	rba_BCL_PkC_Spi_CARRY(regDst_L);

	return regDst_L;
}


rba_BCL_Ret_t rba_BCL_PkC_Mpi_FromOS(
		const uint16 limbs_u16,
		const size_t octetsLen_l,
		const uint8 octets_pau8[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] )
{
	rba_BCL_Ret_t ret = rba_BCL_RET_OK;
	size_t allocLen_l, offset_l, k;
	size_t i;


	allocLen_l = (limbs_u16 * rba_BCL_PkC_Mpi_LIMB_LEN);
	if( (octetsLen_l == 0U) || (octetsLen_l > allocLen_l))
	{
		ret = rba_BCL_ERR_INPUT_LEN;
	}
	if( rba_BCL_RET_OK == ret )
	{
		offset_l = octetsLen_l;
		/* first, handle complete limbs */
		for( i = 0U; i < (octetsLen_l / rba_BCL_PkC_Mpi_LIMB_LEN); i++)
		{
			offset_l -= rba_BCL_PkC_Mpi_LIMB_LEN;
#if (rba_BCL_PkC_Mpi_BITS_PER_LIMB == 32)
			rba_BCL_Core_ENDIAN_B2H_AU8_U32( &octets_pau8[offset_l], mpiDst_paL[i]);
#else
#  error "Unsupported limb size- fix your config!"
#endif
		}

		/* then, handle non-complete limb (if necessary) */
		if( offset_l > 0U)
		{
			mpiDst_paL[i] = 0U;
			for( k = 0U; k < offset_l; k++)
			{
				mpiDst_paL[i] <<= 8U;
				mpiDst_paL[i] += (rba_BCL_PkC_Mpi_Limb_t)(octets_pau8[k]);
			}
			i++;
		}

		/* finally, pad with zeros */
		for( ; i < (size_t)limbs_u16; i++)
		{
			mpiDst_paL[i] = 0U;
		}
	}


	return ret;
}


rba_BCL_Ret_t rba_BCL_PkC_Mpi_ToOS(
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		const size_t octetsLen_l,
		/*@out@*/ uint8 octets_pau8[] )
{
	rba_BCL_Ret_t ret = rba_BCL_RET_OK;
	rba_BCL_PkC_Mpi_Limb_t limb_L = 0U;
	size_t mpiLen_l, offset_l;
	size_t usedLimbs_l, fullLimbs_l, i;


	mpiLen_l = rba_BCL_PkC_Mpi_GetLen(limbs_u16, mpiSrc_paL);
	if( octetsLen_l < mpiLen_l )
	{
		ret = rba_BCL_ERR_BUFSIZE;
	}
	if( rba_BCL_RET_OK == ret )
	{
		offset_l = octetsLen_l;

		/* first, convert full limbs */
		fullLimbs_l = (mpiLen_l / rba_BCL_PkC_Mpi_LIMB_LEN);
		for(i = 0U; i < fullLimbs_l; i++)
		{
			offset_l -= rba_BCL_PkC_Mpi_LIMB_LEN;
#if (rba_BCL_PkC_Mpi_BITS_PER_LIMB == 32)
			rba_BCL_Core_ENDIAN_H2B_U32_AU8( mpiSrc_paL[i], &octets_pau8[offset_l]);
#else
#  error "Unsupported limb size- fix your config!"
#endif
		}

		/* then, convert what remains, and pad zeros */
		usedLimbs_l = rba_BCL_Core_DIVRI_U(mpiLen_l, rba_BCL_PkC_Mpi_LIMB_LEN);
		if( fullLimbs_l < usedLimbs_l)
		{
			limb_L = mpiSrc_paL[fullLimbs_l];
		}
		for( ; offset_l > 0U; offset_l--)
		{
			octets_pau8[offset_l-1U] = (uint8)(limb_L);
			limb_L >>= 8U;
		}
	}


	return ret;
}


#if (rba_BCL_CONFIG_MISC_WITH_LOG == 1)

void rba_BCL_PkC_Mpi_LogMpi(
		const rba_BCL_Misc_Log_Severity_t severity,
		const char label_pac[],
		const uint16 limbs_u16,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[] )
{
	uint16 i, bitsUsed_u16;


	bitsUsed_u16 = rba_BCL_PkC_Mpi_GetLenBits(limbs_u16, mpiSrc_paL);
	rba_BCL_Misc_Log_MsgRaw(
			severity,
			"%s (%u limbs, %u bits used)=0x",
			label_pac,
			(unsigned)(limbs_u16),
			(unsigned)(bitsUsed_u16));
	for( i = limbs_u16; i > 0; i--)
	{
		switch( rba_BCL_PkC_Mpi_LIMB_LEN )
		{
		case 4:
		{
			rba_BCL_Misc_Log_MsgRaw( severity, "%08" rba_BCL_PRIx32 ":", mpiSrc_paL[i-1]);
			break;
		}
		case 8:
		{
			rba_BCL_Misc_Log_MsgRaw( severity, "%016" rba_BCL_PRIx64 ":", mpiSrc_paL[i-1]);
			break;
		}
		default:
		{
			rba_BCL_Misc_Log_MsgRaw( severity, "Cannot print: Unsupported size of rba_BCL_PkC_Mpi_Limb_t!");
			break;
		}
		}
	}
	rba_BCL_Misc_Log_MsgRaw( severity, "\n");
}

#endif /* (rba_BCL_CONFIG_MISC_WITH_LOG == 1) */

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