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
 * $Name______:rba_BCL_Pkc_MontyMULv01$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: MontyMULv01.c 151 2014-10-28 15:27:32Z fgrehl $
 */
/*!
 * \file
 * \brief Montgomery-multiplication, variant 01.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * Modular multiplication routines using Montgomery multiplication.
 * This variant is optimised for low code-segment use (variant v0x).
 * Furthermore, multiplication has been sliced into separate MPI multiplications
 * (variant vx1).
 *
 * Core operations like MAD etc can be found in a different source file, as
 * fast and small implementation is only possible in assembly, e.g., due to
 * carry handling etc.
 *
 * Implementation notes:
 * 	- The multiplication algorithm itself has been derived from the algorithm
 * 	  presented in figure 2.17 in Dhem's PhD Thesis [Dhe98].
 * 	- However, we use the techniques presented in [Wal02], together with the
 * 	  improved bounds. This results in an additional digit needed for the
 * 	  intermediate result; however, we save the effort for final subtractions
 * 	  and have a variant that should be constant-time, i.e., protected against
 * 	  side-channel attacks based on execution timing.
 * 	  Furthermore, as also argued in [Wal02], carry effects in the additional
 * 	  two bits (for our software implementation, resulting in an additional
 * 	  digit), are only of use to a side-channel attacker for moduli that have
 * 	  all bits in the most-significant digit set.
 *
 * References:
 * 	- [Koc96] Cetin Kaya Koc and Tolga Acar and Burton S. Kaliski Jr. Analyzing
 * 	  and Comparing Montgomery Algorithms. IEEE Micro vol. 16 no. 3, Jun 1996.
 * 	- [HAC96] Alfred J. Menezes and and Paul C. van Oorschot and Scott A.
 * 	  Vanstone. Handbook of Applied Cryptography. CRC Press Series on Discrete
 * 	  Mathematics and Its Application, 1996.
 * 	- [Dhe98] Jean-Francois Dhem. Design of an efficient public-key
 * 	  cryptographic library for RISC-based smart cards. PhD thesis, Universitee
 * 	  catholique de Louvain, Louvain-la-Neuve, May 1998.
 * 	- [Wal02] Colin D. Walter. Precise Bounds for Montgomery Multiplication and
 * 	  some Potentially Insecure RSA Moduli. CT-RSA 2002, LNCS 2271, 2002.
 * 	- [Gue12a] Shay Gueron. Efficient Software Implementations of Modular
 * 	  Exponentiation. Journal of Cryptographic Engineering vol. 2 no. 1, 2012.
 * 	- [Gue12b] Shay Gueron and Vlad Krasnov. Speeding up Big-Numbers Squaring.
 * 	  Ninth International Conference on Information Technology, 2012.
 */
#include "rba_BCL_Pkc_MontyMULv01.h"
#include "rba_BCL_Core_common.h"
#include "rba_BCL_Pkc_spi_asm.h"


/************************************************************
 * Private type definitions
 */


/************************************************************
 * C preprocessor definitions
 */


/************************************************************
 * Private declarations
 */

#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"     
 
/*!
 * \brief Start computation of RR=R^2 mod N.
 * 	\param[in,out] ctx_ps			Pointer to context buffer.
 * 	\param[in,out] modulusCtx_ps	Pointer to modulus context buffer.
 * 	\param mpiTmpBuf_paL			Pointer to temporary MPI (\a m_u16 limbs).
 *
 * Compute the conversion constant RR = R^2 mod N, 0 < RR < N.
 *
 * More specifically, compute RR based on the values of mpiN_paL, n_u16 and
 * m_u16 in the MULv0x context at \a modulusCtx_ps. Store the result in the
 * buffer at mpiRR_paL in the same context.
 * The temporary buffer at \a mpiTmp_paL needs to have at least m_u16 limbs,
 * and may be changed after RrRun() returned #rba_BCL_RET_OK.
 *
 * To actually compute RR, call this function once to setup the computation
 * and then call RrRun() one or multiple times with the same,
 * *unchanged* parameters. I.e., you are not allowed to change any of the
 * referred buffers between calls.
 *
 * This basically implements a binary division algorithm operating in-place on
 * the result buffer. As we are only interested in the remainder, we never
 * store the quotient.
 * To save computations we store the subtraction result in a temporary buffer
 * until we know whether this leads to a negative result (in which we throw the
 * result away) or non-negative one.
 *
 * In fact, this is very simple but rather slow. However, the computation needs
 * to be performed only once for a given modulus. Faster techniques like
 * Montgomery or Barrett reduction cannot be applied, as both need pre-computed
 * constants that are dual (in some sense) to the one that is computed here.
 */
static
void RrPrepare(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		/*@partial@*/ const rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] );


/*!
 * \brief Further compute RR=R^2 mod N.
 * 	\param[in,out] ctx_ps			Pointer to context buffer.
 * 	\param[in,out] modulusCtx_ps	Pointer to modulus context buffer.
 * 	\param mpiTmpBuf_paL			Pointer to temporary MPI (\a m_u16 limbs).
 * 	\return #rba_BCL_RET_OK			Computation finished.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing. Call again.
 *
 * Further compute the conversion constant RR = R^2 mod N, 0 < RR < N.
 *
 * To actually compute RR, call RrPrepare() once to setup the
 * computation and then call this functions until it returns a value different
 * from #rba_BCL_RET_AGAIN.
 *
 * 	- Returns #rba_BCL_RET_AGAIN if the computation is still ongoing. Call this
 * 	  function again, using the same parameters.
 * 	- Returns #rba_BCL_RET_OK when the computation has been finished. Now, the first
 * 	  \a m_u16 limbs of mpiRR_paL in \a modulusCtx_ps contain the wanted result.
 * 	  If \a n_u16 differs from \a m_u16, then RR will have most-significant
 * 	  limb that is equal to zero.
 */

static
rba_BCL_Ret_t RrRun(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		/*@partial@*/ const rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] );


/************************************************************
 * Private implementation
 */

static
void RrPrepare(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		/*@partial@*/ const rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] )
{
	rba_BCL_PkC_Mpi_Limb_t magnitudeMask_L;
	uint16 modulusBits_u16;
	/* short-cuts */
	const rba_BCL_PkC_Mpi_Limb_t *mpiN_paL = modulusCtx_ps->mpiN_paL;
	rba_BCL_PkC_Mpi_Limb_t *mpiTmpA_paL = mpiTmpBuf_paL;
	rba_BCL_PkC_Mpi_Limb_t *mpiRR_paL = modulusCtx_ps->mpiRR_paL;
	uint16 n_u16 = modulusCtx_ps->n_u16;
	uint16 m_u16 = modulusCtx_ps->m_u16;


	/* Zero first buffer, and make sure MSL is zero */
	rba_BCL_PkC_Mpi_FromZero(m_u16, mpiRR_paL);
	mpiTmpA_paL[m_u16-1U] = 0U;

	modulusBits_u16 = rba_BCL_PkC_Mpi_GetLenBits(n_u16, mpiN_paL);
	ctx_ps->slice_u.init_s.divisions_u16 =
			((2U * m_u16 * (uint16)rba_BCL_PkC_Mpi_BITS_PER_LIMB) - modulusBits_u16);
	ctx_ps->slice_u.init_s.tmpIsValid_b = FALSE;


	/* First subtraction is free. However, we have to fix the sign bits. */
	(void)rba_BCL_PkC_Mpi_Subtract(n_u16, mpiRR_paL, mpiN_paL, mpiRR_paL);
	modulusBits_u16 =
				((n_u16 * (uint16)rba_BCL_PkC_Mpi_BITS_PER_LIMB) - modulusBits_u16);
	magnitudeMask_L = ((~((rba_BCL_PkC_Mpi_Limb_t)0)) >> modulusBits_u16);
	mpiRR_paL[n_u16-1] &= magnitudeMask_L;
}


static
rba_BCL_Ret_t RrRun(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		/*@partial@*/ const rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] )
{
	rba_BCL_PkC_Mpi_Limb_t carry_L, borrow_L;
	rba_BCL_PkC_Mpi_Limb_t *mpiA_paL, *mpiB_paL;
	rba_BCL_Ret_t ret = rba_BCL_RET_AGAIN;
	uint16 divisions_u16;
	/* short-cuts */
	rba_BCL_PkC_Mpi_Limb_t *mpiTmpA_paL = mpiTmpBuf_paL;
	const rba_BCL_PkC_Mpi_Limb_t *mpiN_paL = modulusCtx_ps->mpiN_paL;
	rba_BCL_PkC_Mpi_Limb_t *mpiRR_paL = modulusCtx_ps->mpiRR_paL;
	uint16 n_u16 = modulusCtx_ps->n_u16;
	uint16 m_u16 = modulusCtx_ps->m_u16;


	divisions_u16 = ctx_ps->slice_u.init_s.divisions_u16;
	if( divisions_u16 > 0U )
	{
		if( ctx_ps->slice_u.init_s.tmpIsValid_b )
		{
			mpiA_paL = mpiTmpA_paL;
			mpiB_paL = mpiRR_paL;
		}
		else
		{
			mpiA_paL = mpiRR_paL;
			mpiB_paL = mpiTmpA_paL;
		}

		carry_L  = rba_BCL_PkC_Mpi_ShiftLeft1(n_u16, mpiA_paL, mpiA_paL);
		borrow_L = rba_BCL_PkC_Mpi_Subtract(n_u16, mpiA_paL, mpiN_paL, mpiB_paL);
		/* subtraction successful => swap A and B */
		if( carry_L == borrow_L)
		{
			ctx_ps->slice_u.init_s.tmpIsValid_b =
					!(ctx_ps->slice_u.init_s.tmpIsValid_b );
		}

		divisions_u16--;
		ctx_ps->slice_u.init_s.divisions_u16 = divisions_u16;
	}
	else
	{
		if( ctx_ps->slice_u.init_s.tmpIsValid_b )
		{
			rba_BCL_PkC_Mpi_FromMpi(m_u16, mpiTmpA_paL, mpiRR_paL);
		}
		ret = rba_BCL_RET_OK;
	}

	return ret;
}


/************************************************************
 * Public implementation
 */

void rba_BCL_PkC_MontyMULv01_InitFromModulusCtx(
		/*@out@*/ rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] )
{
	/* MISRA RULE 11.5 VIOLATION: qualifier loss necessary as context struct
	 *   is abstract in the sense that it also works when modulus context needs
	 *   to be filled. */
	ctx_ps->modulusCtx_ps = (rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *)modulusCtx_ps;
	ctx_ps->mpiTmpA_paL = mpiTmpBuf_paL;
}


void rba_BCL_PkC_MontyMULv01_InitPrepare(
		/*@out@*/ rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		/*@partial@*/ rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] )
{
	/* short-cuts */
	const rba_BCL_PkC_Mpi_Limb_t *mpiN_paL = modulusCtx_ps->mpiN_paL;


	ctx_ps->modulusCtx_ps = modulusCtx_ps;
	ctx_ps->mpiTmpA_paL = mpiTmpBuf_paL;

	/* compute rnDash and start computation of RR */
	modulusCtx_ps->rnDash_L = rba_BCL_PkC_Mpi_InvNegModR( mpiN_paL[0] );
	RrPrepare( ctx_ps, modulusCtx_ps, mpiTmpBuf_paL );
}


rba_BCL_Ret_t rba_BCL_PkC_MontyMULv01_InitRun(
		/*@out@*/ rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		/* MISRA RULE 16.7 VIOLATION: no const qualifier for PkC/MUL interface consistency */
		/*@partial@*/ rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] )
{
	return RrRun( ctx_ps, modulusCtx_ps, mpiTmpBuf_paL );
}


void rba_BCL_PkC_MontyMULv01_EncodePrepare(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] )
{
	rba_BCL_PkC_MontyMULv01_MulPrepare(
			ctx_ps,
			mpiSrc_paL,
			ctx_ps->modulusCtx_ps->mpiRR_paL,
			mpiDst_paL );
}


rba_BCL_Ret_t rba_BCL_PkC_MontyMULv01_EncodeRun(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] )
{
	return rba_BCL_PkC_MontyMULv01_MulRun(
				ctx_ps,
				mpiSrc_paL,
				ctx_ps->modulusCtx_ps->mpiRR_paL,
				mpiDst_paL );
}


void rba_BCL_PkC_MontyMULv01_DecodePrepare(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] )
{
	rba_BCL_PkC_Mpi_FromU8( ctx_ps->modulusCtx_ps->m_u16, 1U, ctx_ps->mpiTmpA_paL );
	rba_BCL_PkC_MontyMULv01_MulPrepare(
			ctx_ps,
			mpiSrc_paL,
			ctx_ps->mpiTmpA_paL,
			mpiDst_paL );
}


rba_BCL_Ret_t rba_BCL_PkC_MontyMULv01_DecodeRun(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] )
{
	return rba_BCL_PkC_MontyMULv01_MulRun(
				ctx_ps,
				mpiSrc_paL,
				ctx_ps->mpiTmpA_paL,
				mpiDst_paL );
}


void rba_BCL_PkC_MontyMULv01_MulPrepare(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		/*@unused@*/ const rba_BCL_PkC_Mpi_Limb_t mpiX_paL[],
		/*@unused@*/ const rba_BCL_PkC_Mpi_Limb_t mpiY_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiP_paL[] )
{
	rba_BCL_Core_PARAM_UNUSED(mpiX_paL);	/* for symmetry with *MulRun */
	rba_BCL_Core_PARAM_UNUSED(mpiY_paL);	/* for symmetry with *MulRun */


	ctx_ps->slice_u.mul_s.xLoop_u16 = 0U;
	ctx_ps->slice_u.mul_s.reduceNext_b = FALSE;

	/* prepare accumulator */
	rba_BCL_PkC_Mpi_FromZero( ctx_ps->modulusCtx_ps->m_u16, mpiP_paL );
}


rba_BCL_Ret_t rba_BCL_PkC_MontyMULv01_MulRun(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiX_paL[],
		const rba_BCL_PkC_Mpi_Limb_t mpiY_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiP_paL[] )
{
	rba_BCL_PkC_Mpi_Limb_t regX_L, regY_L, regP_L, regN_L;
	rba_BCL_PkC_Mpi_Limb_t regQ_L;
	rba_BCL_PkC_Mpi_Limb_t regPHi_L, regPLo_L;	/* MAD results */
	rba_BCL_PkC_Mpi_Limb_t regrnDash_L;
	const rba_BCL_PkC_Mpi_Limb_t *mpiN_paL;
	uint16 i, k;
	rba_BCL_Ret_t ret = rba_BCL_RET_OK;
	/* short-cuts */
	const uint16 n_u16 = ctx_ps->modulusCtx_ps->n_u16;
	const uint16 m_u16 = ctx_ps->modulusCtx_ps->m_u16;

	rba_BCL_PkC_Spi_PREPARE();


	i = ctx_ps->slice_u.mul_s.xLoop_u16;
	if( i < m_u16 )
	{
		if( !(ctx_ps->slice_u.mul_s.reduceNext_b) )
		{
			/* P'_i = P_{i-1} + X[i]*Y */
			regX_L = mpiX_paL[i];
			regPHi_L = 0U;
			for( k = 0U; k < m_u16; k++)
			{
				regY_L = mpiY_paL[k];
				regP_L = mpiP_paL[k];
				rba_BCL_PkC_Spi_MAD2( regX_L, regY_L, regP_L, regPHi_L, regPHi_L, regPLo_L );
				mpiP_paL[k] = regPLo_L;
			}
			ctx_ps->slice_u.mul_s.cLo_L = regPHi_L;
		}
		else
		{
			/* q = rnDash * P[0] */
			regrnDash_L = ctx_ps->modulusCtx_ps->rnDash_L;
			regP_L = mpiP_paL[0];
			rba_BCL_PkC_Spi_MUL_LO( regrnDash_L, regP_L, regQ_L);
			/* P = (P+(q*N)) div r */
			mpiN_paL = ctx_ps->modulusCtx_ps->mpiN_paL;
			regN_L = mpiN_paL[0];
			rba_BCL_PkC_Spi_MAD_HI( regQ_L, regN_L, regP_L, regPHi_L);
			for( k = 1U; k < n_u16; k++)
			{
				regP_L = mpiP_paL[k];
				regN_L = mpiN_paL[k];
				rba_BCL_PkC_Spi_MAD2( regQ_L, regN_L, regP_L, regPHi_L, regPHi_L, regPLo_L );
				mpiP_paL[k-1] = regPLo_L;
			}
			if( m_u16 > n_u16 )
			{
				/* additional carry propagation for m = n+1 */
				regP_L = mpiP_paL[m_u16-1];
				rba_BCL_PkC_Spi_ADD2I( regPHi_L, 0U, regP_L, regPHi_L, regPLo_L);
				mpiP_paL[m_u16-2] = regPLo_L;
			}
			mpiP_paL[m_u16-1] = ctx_ps->slice_u.mul_s.cLo_L + regPHi_L;

			(ctx_ps->slice_u.mul_s.xLoop_u16)++;
		}

		ctx_ps->slice_u.mul_s.reduceNext_b =
				!(ctx_ps->slice_u.mul_s.reduceNext_b);
		ret = rba_BCL_RET_AGAIN;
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