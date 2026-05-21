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
 * $Name______:rba_BCL_Pkc_GigaEXPv1101$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/










































































































































/*****************************************************************
 * $Id: 0614f7e84879e2429cbb97b73fca5213652d1b16 $
 * DO NOT MODIFY! This file is auto-generated!
 */
/*!
 * \file
 * \brief Montgomery-multiplication based exponentiation, sliced on modular
 * 	multiplication / modular squaring level.
 * 
 * \author Christoph Poepper, ESCRYPT GmbH
 *         <christoph.poepper@escrypt.com>
 *
 * Modular exponentiation routines, based on Montgomery Ladder, and auxiliary
 * helper routines.
 *
 * This variant is sliced on the modular multiplication/modular squaring level.
 * I.e., the maximum slice size is defined by the slice size of the underlying
 * multiplication routine.
 *
 * Based on the improved bounds of Walter [Wal02] it is guaranteed that the
 * result after the exponentiation is strictly smaller than the modulus.
 *
 * References:
 * 	- [Wal02] Colin D. Walter. Precise Bounds for Montgomery Multiplication and
 * 	  some Potentially Insecure RSA Moduli. CT-RSA 2002, LNCS 2271, 2002.
 *
 * Implementation notes:
 * 	- We require #rba_BCL_PkC_GigaEXPv1101_TMP_MPI_SPACES full-size GIGA MPIs temporary
 * 	  storage in rba_BCL_PkC_GigaEXPv1101_Init(). Each space has #rba_BCL_PkC_Mpi_LIMBS_PER_GIGA
 * 	  limbs, used as follows:
 * 		- mpiR (exponentiation, R[0] and R[1] used in the Montgomery ladder)
 * 		- #rba_BCL_PkC_MontyMULv01_TMP_MPI_SPACES temporary storage for conversions,
 * 		  multiplication and squaring
 * 	- We currently only support an init function that accepts the modulus as
 * 	  octet string. Future variants may also support passing a modulus context
 * 	  itself, e.g., stored in flash.
 */
#include "rba_BCL_Pkc_GigaEXPv1101.h"
#include "rba_BCL_Core_au8lib.h"


/************************************************************
 * Private type definitions
 */

/************************************************************
 * C preprocessor definitions
 */

/*
 * State encoding: minimum Hamming distance 2 to counter (some) fault attacks.
 * Here, we count up in the right nibble and invert in the left one.
 */
/*! State: invalid. I.e., the state is currently not valid e.g. due to errors */
#define STATE_INVALID							0xF0
/*! State: rba_BCL_PkC_GigaEXPv1101_InitPrepare() passed */
#define STATE_INIT_PREPARE_DONE				0xE1
/*! State: Initialisation done. May compute exponentiations now */
#define STATE_INIT_DONE						0xD2
/*! State in pow: rba_BCL_PkC_MontyMULv01_EncodePrepare() passed */
#define STATE_EXP_ENCODE_PREPARE_DONE			0xC3
/*! State in pow: encoding passed, start with first loop from Montgomery ladder */
#define STATE_EXP_ENCODE_DONE					0xB4
/*! State in pow: Initial rba_BCL_PkC_MontyMULv01_SqrPrepare() passed */
#define STATE_EXP_INITIAL_SQUARE_PREPARE_DONE	0xA5
/*! State in pow: rba_BCL_PkC_MontyMULv01_MulPrepare() is next */
#define STATE_EXP_MUL_NEXT						0x96
/*! State in pow: rba_BCL_PkC_MontyMULv01_MulPrepare() passed */
#define STATE_EXP_MUL_PREPARE_DONE				0x87
/*! State in pow: rba_BCL_PkC_MontyMULv01_SqrPrepare() is next */
#define STATE_EXP_SQUARE_NEXT					0x78
/*! State in pow: rba_BCL_PkC_MontyMULv01_SqrPrepare() passed */
#define STATE_EXP_SQUARE_PREPARE_DONE			0x69
/*! State in pow: rba_BCL_PkC_MontyMULv01_DecodePrepare() is next */
#define STATE_EXP_DECODE_NEXT					0x5A
/*! State in pow: rba_BCL_PkC_MontyMULv01_DecodePrepare() passed */
#define STATE_EXP_DECODE_PREPARE_DONE			0x4B

/************************************************************
 * Private implementation
 */

/************************************************************
 * Public implementation
 */
 
#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"     

rba_BCL_Ret_t rba_BCL_PkC_GigaEXPv1101_InitPrepare(
		/*@out@*/ rba_BCL_PkC_GigaEXPv1101_Ctx_st *ctx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[],
		const size_t modulusLen_l,
		const uint8 modulus_pau8[] )
{
	rba_BCL_Ret_t ret;


	ctx_ps->state_u8 = STATE_INVALID;
	ctx_ps->mpiTmpBuf_paL = mpiTmpBuf_paL;


	/*
	 * initialise integrated contexts
	 */
	ret = rba_BCL_PkC_MontyMULv0x_InitModulusCtx(
			&ctx_ps->modulusCtx_s,
			rba_BCL_PkC_Mpi_LIMBS_PER_GIGA,
			modulusLen_l,
			modulus_pau8,
			&ctx_ps->mpiBuf_aL[0] );
	if( rba_BCL_RET_OK == ret )
	{
		ctx_ps->state_u8 = STATE_INIT_PREPARE_DONE;
		rba_BCL_PkC_MontyMULv01_InitPrepare(
				&ctx_ps->mulCtx_s,
				&ctx_ps->modulusCtx_s,
				&mpiTmpBuf_paL[2 * rba_BCL_PkC_Mpi_LIMBS_PER_GIGA] );
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_PkC_GigaEXPv1101_InitRun(
		/*@out@*/ rba_BCL_PkC_GigaEXPv1101_Ctx_st *ctx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[],
		/*@unused@*/ const size_t modulusLen_l,
		/*@unused@*/ const uint8 modulus_pau8[] )
{
	rba_BCL_Ret_t ret;
	rba_BCL_Core_PARAM_UNUSED(modulusLen_l);	/* symmetry with *InitPrepare() */
	rba_BCL_Core_PARAM_UNUSED(modulus_pau8);	/* symmetry with *InitPrepare() */


	switch( ctx_ps->state_u8 )
	{
	case STATE_INIT_PREPARE_DONE:
	{
		ret = rba_BCL_PkC_MontyMULv01_InitRun(
				&ctx_ps->mulCtx_s,
				&ctx_ps->modulusCtx_s,
				&mpiTmpBuf_paL[2 * rba_BCL_PkC_Mpi_LIMBS_PER_GIGA] );
		if( rba_BCL_RET_OK == ret )
		{
			ctx_ps->state_u8 = STATE_INIT_DONE;
		}
		break;
	}
	default:
	{
		ctx_ps->state_u8 = STATE_INVALID;
		ret = rba_BCL_ERR_STATE;

		break;
	}
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_PkC_GigaEXPv1101_PowPrepare(
		rba_BCL_PkC_GigaEXPv1101_Ctx_st *ctx_ps,
		const size_t exponentLen_l,
		const uint8 exponent_pau8[],
		const rba_BCL_PkC_Mpi_Limb_t base_paL[],
		/* MISRA RULE 16.7 VIOLATION: no const qualifier for PkC/EXP interface consistency */
		rba_BCL_PkC_Mpi_Limb_t power_paL[] )
{
	size_t expBits_l;
	rba_BCL_Ret_t ret = rba_BCL_ERR_INPUT_LEN;
	/* R for Montgomery Ladder */
	rba_BCL_PkC_Mpi_Limb_t *mpiR_paL = &ctx_ps->mpiTmpBuf_paL[0];
	rba_BCL_Core_PARAM_UNUSED(power_paL);	/* symmetry with *PowRun() */


	switch( ctx_ps->state_u8)
	{
	case STATE_INIT_DONE:
	case STATE_EXP_ENCODE_PREPARE_DONE:
	case STATE_EXP_ENCODE_DONE:
	case STATE_EXP_INITIAL_SQUARE_PREPARE_DONE:
	case STATE_EXP_MUL_NEXT:
	case STATE_EXP_MUL_PREPARE_DONE:
	case STATE_EXP_SQUARE_NEXT:
	case STATE_EXP_SQUARE_PREPARE_DONE:
	case STATE_EXP_DECODE_NEXT:
	case STATE_EXP_DECODE_PREPARE_DONE:
	{
		/* 0 <= base implicit (unsigned storage) */
		/* base < N */
		if( 0 > rba_BCL_PkC_Mpi_Compare(
				rba_BCL_PkC_Mpi_LIMBS_PER_GIGA,
				base_paL,
				ctx_ps->modulusCtx_s.mpiN_paL))
		{
			/* start conversion */
			rba_BCL_PkC_MontyMULv01_EncodePrepare(
					&ctx_ps->mulCtx_s,
					base_paL,
					&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 0 ] );

			expBits_l = rba_BCL_Core_Au8Lib_GetLenBits( exponentLen_l, exponent_pau8 );

			ctx_ps->state_u8 = STATE_EXP_ENCODE_PREPARE_DONE;
			ctx_ps->expBitNo_u16 = (uint16)((8U * exponentLen_l) - expBits_l );

			ret = rba_BCL_RET_OK;
		}

		break;
	}
	default:
	{
		ret = rba_BCL_ERR_STATE;
		ctx_ps->state_u8 = STATE_INVALID;

		break;
	}
	}

	return ret;
}


rba_BCL_Ret_t rba_BCL_PkC_GigaEXPv1101_PowRun(
		rba_BCL_PkC_GigaEXPv1101_Ctx_st *ctx_ps,
		const size_t exponentLen_l,
		const uint8 exponent_pau8[],
		const rba_BCL_PkC_Mpi_Limb_t base_paL[],
		rba_BCL_PkC_Mpi_Limb_t power_paL[] )
{
	rba_BCL_Ret_t ret = rba_BCL_RET_AGAIN;
	uint8 expBit_u8;
	/* short-cuts */
	uint16 n_u16 = ctx_ps->modulusCtx_s.n_u16;
	/* R for Montgomery Ladder */
	rba_BCL_PkC_Mpi_Limb_t *mpiR_paL = &ctx_ps->mpiTmpBuf_paL[0];


	switch( ctx_ps->state_u8 )
	{
	case STATE_EXP_ENCODE_PREPARE_DONE:
	{
		/* Convert base to Montgomery form, and store in R[0] */
		ret = rba_BCL_PkC_MontyMULv01_EncodeRun(
				&ctx_ps->mulCtx_s,
				base_paL,
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 0 ] );
		if( rba_BCL_RET_OK == ret )
		{
			ctx_ps->state_u8 = STATE_EXP_ENCODE_DONE;
			ret = rba_BCL_RET_AGAIN;
		}

		break;
	}
	case STATE_EXP_ENCODE_DONE:
	{
		rba_BCL_PkC_MontyMULv01_SqrPrepare(
				&ctx_ps->mulCtx_s,
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 0 ],
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 1 ] );
		ctx_ps->state_u8 = STATE_EXP_INITIAL_SQUARE_PREPARE_DONE;
		ret = rba_BCL_RET_AGAIN;

		break;
	}
	case STATE_EXP_INITIAL_SQUARE_PREPARE_DONE:
	{
		/* Unrolled first loop */
		/* R[1] = x^2 */
		ret = rba_BCL_PkC_MontyMULv01_SqrRun(
				&ctx_ps->mulCtx_s,
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 0 ],
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 1 ] );
		if( rba_BCL_RET_OK == ret )
		{
			ctx_ps->state_u8 = STATE_EXP_MUL_NEXT;
			ret = rba_BCL_RET_AGAIN;
		}

		break;
	}
	case STATE_EXP_MUL_NEXT:
	{
		(ctx_ps->expBitNo_u16)++;
		if( ctx_ps->expBitNo_u16 == (uint16)(exponentLen_l * 8U))
		{
			ctx_ps->state_u8 = STATE_EXP_DECODE_NEXT;
		}
		else
		{
			/* Multiply; R[1 - expBit_u8] = R[0] * R[1] */
			rba_BCL_PkC_MontyMULv01_MulPrepare(
					&ctx_ps->mulCtx_s, &mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 0 ],
					&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 1 ],
					power_paL );
			ctx_ps->state_u8 = STATE_EXP_MUL_PREPARE_DONE;
		}

		break;
	}
	case STATE_EXP_MUL_PREPARE_DONE:
	{
		/* Multiply; R[1 - expBit_u8] = R[0] * R[1] */
		expBit_u8 = rba_BCL_Core_Au8Lib_ExtractBit( exponent_pau8, (size_t)(ctx_ps->expBitNo_u16) );
		ret = rba_BCL_PkC_MontyMULv01_MulRun(
				&ctx_ps->mulCtx_s,
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 0 ],
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 1 ],
				power_paL );
		if( rba_BCL_RET_OK == ret )
		{
			/* Copy result into correct R[1-b] */
			rba_BCL_PkC_Mpi_FromMpi(
					ctx_ps->modulusCtx_s.m_u16,
					power_paL,
					&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * (1 - expBit_u8) ] );
			ctx_ps->state_u8 = STATE_EXP_SQUARE_NEXT;
			ret = rba_BCL_RET_AGAIN;
		}

		break;
	}
	case STATE_EXP_SQUARE_NEXT:
	{
		/* Square; R[expBit_u8] = R[expBit_u8]^2 */
		expBit_u8 = rba_BCL_Core_Au8Lib_ExtractBit( exponent_pau8, (size_t)(ctx_ps->expBitNo_u16) );
		rba_BCL_PkC_MontyMULv01_SqrPrepare(
				&ctx_ps->mulCtx_s,
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * (expBit_u8) ],
				power_paL );
		ctx_ps->state_u8 = STATE_EXP_SQUARE_PREPARE_DONE;

		break;
	}
	case STATE_EXP_SQUARE_PREPARE_DONE:
	{
		/* Square; R[expBit_u8] = R[expBit_u8]^2 */
		expBit_u8 = rba_BCL_Core_Au8Lib_ExtractBit( exponent_pau8, (size_t)(ctx_ps->expBitNo_u16) );
		ret = rba_BCL_PkC_MontyMULv01_SqrRun(
				&ctx_ps->mulCtx_s,
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * (expBit_u8) ],
				power_paL );
		if( rba_BCL_RET_OK == ret )
		{
			/* Copy result into correct R[b] */
			rba_BCL_PkC_Mpi_FromMpi(
					ctx_ps->modulusCtx_s.m_u16,
					power_paL,
					&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * (expBit_u8) ] );
			ctx_ps->state_u8 = STATE_EXP_MUL_NEXT;
			ret = rba_BCL_RET_AGAIN;
		}

		break;
	}
	case STATE_EXP_DECODE_NEXT:
	{
		rba_BCL_PkC_MontyMULv01_DecodePrepare(
				&ctx_ps->mulCtx_s,
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 0 ],
				power_paL);
		ctx_ps->state_u8 = STATE_EXP_DECODE_PREPARE_DONE;

		break;
	}
	case STATE_EXP_DECODE_PREPARE_DONE:
	{
		/* Convert result to normal form */
		ret = rba_BCL_PkC_MontyMULv01_DecodeRun(
				&ctx_ps->mulCtx_s,
				&mpiR_paL[rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * 0 ],
				power_paL);
		if( rba_BCL_RET_OK == ret )
		{
			rba_BCL_PkC_Mpi_ZeroExtend(
					(uint16)rba_BCL_PkC_Mpi_LIMBS_PER_GIGA, n_u16, power_paL);
			/* ready for next rba_BCL_PkC_GigaEXPv1101_PowPrepare() */
			ctx_ps->state_u8 = STATE_INIT_DONE;
		}

		break;
	}
	default:
	{
		ctx_ps->state_u8 = STATE_INVALID;
		ret = rba_BCL_ERR_STATE;

		break;
	}
	}	/* switch(ctx_ps->state_u8) */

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