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
 * $Name______:rba_BCL_Pkc_MontyMULv01$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/



























































































































/*****************************************************************
 * $Id: d1c91760eb68c90a64eb3453695166c4cf2ad789 $
 * DO NOT MODIFY! This file is auto-generated!
 */
/*!
 * \file
 * \brief Montgomery-multiplication based multiplication, variant 01.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * Modular multiplication routines, based on a code-segment optimised variant of
 * Montgomery multiplication, and auxiliary helper routines (variant v0x).
 * Furthermore, multiplication has been sliced into seperate MPI multiplications
 * (variant vx1).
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
 */

#ifndef RBA_BCL_PKC_MONTYMULV01_H
#define RBA_BCL_PKC_MONTYMULV01_H

#include "rba_BCL_Pkc_MontyMULv0x.h"


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Number of full-size MPIs need for temporary storage.
 *
 * This define holds the number of full-size temporary MPIs that need to be
 * available when running functions from this module. I.e., the number of
 * MPIs that are referred by the \a mpiTmpBuf_paL pointer.
 *
 * Here, we need one MPI for the following functions:
 * 	- rba_BCL_PkC_MontyMULv01_InitPrepare() and rba_BCL_PkC_MontyMULv01_InitRun(),
 * 	- rba_BCL_PkC_MontyMULv01_DecodePrepare() and rba_BCL_PkC_MontyMULv01_DecodeRun().
 *
 * Encoding and multiplication does not use temporary storage in this variant.
 */
#define rba_BCL_PkC_MontyMULv01_TMP_MPI_SPACES	1


/************************************************************
 * Type definitions
 */

/*!
 * \brief Context type for Montgomery arithmetic v01.
 *
 * This context type encapsulates parameters and pointers to parameters that
 * are needed by this Montgomery multiplication routines.
 *
 * It does however *not* actually store any MPI.
 */
typedef struct rba_BCL_PkC_MontyMULv01_Ctx_s
{
	rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps;
									/*!< Pointer to modulus context */
	rba_BCL_PkC_Mpi_Limb_t *mpiTmpA_paL;	/*!< Pointer to temporary MPI (m limbs) */

	union {
		/*! State used during rba_BCL_PkC_MontyMULv01_InitPrepare() and
		 *  rba_BCL_PkC_MontyMULv01_InitRun() */
		struct {
			uint16 divisions_u16;			/*!< Number of divisions left */
			boolean tmpIsValid_b;				/*!< #TRUE if mpiTmpA_paL is valid,
												 #FALSE if mpiRR_paL is valid. */
		} init_s;

		/*! State used during rba_BCL_PkC_MontyMULv01_MulPrepare() and
		 *  rba_BCL_PkC_MontyMULv01_MulRun() */
		struct {
			rba_BCL_PkC_Mpi_Limb_t cLo_L;			/*!< Carry between mul and red */
			uint16 xLoop_u16;				/*!< Current outer loop counter */
			boolean reduceNext_b;				/*!< Current phase.
										#TRUE: compute (P+(q*N) next;
										#FALSE: compute P'_i = P_{i-1} + X[i]*Y
											next. */
		} mul_s;
	} slice_u;
} rba_BCL_PkC_MontyMULv01_Ctx_st;



/************************************************************
 * Public declarations
 */


















#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  

/*!
 * \brief Initialise MontyMULv01 context from valid modulus context.
 * 	\param[out] ctx_ps			Pointer to context buffer.
 * 	\param[in] modulusCtx_ps	Pointer to valid modulus context.
 * 	\param mpiTmpBuf_paL		Pointer to #rba_BCL_PkC_MontyMULv01_TMP_MPI_SPACES
 * 								temporary MPIs.
 *
 * Initialise the context buffer at \a ctx_ps for the use together with the
 * modulus context at \a modulusCtx_ps.
 * The modulus context shall be already filled with valid constants, e.g.
 * because it has been pre-computed and stored in flash.
 * After initialisation, the context at \a ctx_ps may be used for normal
 * operation such as Montgomery multiplication.
 *
 * The caller has to ensure that the provided modulus context can be used with
 * the (configured) context. I.e. the arithmetic size in the modulus context
 * has to fit in the allocation done for the context.
 *
 * Note: this is an alternative to the rba_BCL_PkC_MontyMULv01_InitPrepare() and
 * 	rba_BCL_PkC_MontyMULv01_InitRun() functions that shall be used when only the modulus
 * 	is known and constants need to be computed.
 */
extern
void rba_BCL_PkC_MontyMULv01_InitFromModulusCtx(
		/*@out@*/ rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] );


/*!
 * \brief Initialise MontyMULv01 context.
 * 	\param[out] ctx_ps				Pointer to context buffer.
 * 	\param[in,out] modulusCtx_ps	Pointer to modulus context buffer.
 * 	\param mpiTmpBuf_paL			Pointer to #rba_BCL_PkC_MontyMULv01_TMP_MPI_SPACES
 * 									temporary MPIs.
 *
 * Initialise Montgomery multiplier context. That is, compute constants
 * necessary for conversion to Montgomery form, and computation of
 * Montgomery multiplication for the modulus already set in the modulus context
 * at \a modulusCtx_ps. That is, this function assumes that all fields in the
 * modulus context except \a rnDash_L have been filled, in particular, pointers
 * are backed by storage. This function will then compute \a rnDash_L and
 * the *value* RR stored at \a mpiRR_paL.
 *
 * The caller has to ensure that the provided modulus context can be used with
 * the (configured) context. I.e. the arithmetic size in the modulus context
 * has to fit in the allocation done for the context.
 *
 * To actually compute the initialisation operation, call
 * rba_BCL_PkC_MontyMULv01_InitRun() one or more times.
 *
 * Note: this function is an alternative to rba_BCL_PkC_MontyMULv01_InitFromModulusCtx()
 * 	that shall be used if the constants have already been pre-computed.
 */
extern
void rba_BCL_PkC_MontyMULv01_InitPrepare(
		/*@out@*/ rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		/*@partial@*/ rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] );


/*!
 * \brief Actually initialise MontyMULv01 context.
 * 	\param[in,out] ctx_ps			Pointer to context buffer.
 * 	\param[in,out] modulusCtx_ps	Pointer to modulus context buffer.
 * 	\param mpiTmpBuf_paL			Pointer to #rba_BCL_PkC_MontyMULv01_TMP_MPI_SPACES
 * 									temporary MPIs.
 * 	\return #rba_BCL_RET_OK			Computation finished.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing, call again.
 *
 * Actually initialise context. After successfully calling
 * rba_BCL_PkC_MontyMULv01_InitPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_MontyMULv01_InitPrepare() and rba_BCL_PkC_MontyMULv01_InitRun()
 * shall be provided consistent parameters.
 */

extern
rba_BCL_Ret_t rba_BCL_PkC_MontyMULv01_InitRun(
		/*@out@*/ rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		/*@partial@*/ rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[] );
		


/*!
 * \brief Start conversion of MPI into internal format.
 * 	\param[in] ctx_ps	Pointer to valid context.
 * 	\param[in] mpiSrc_paL	Pointer to MPI in standard format (m limbs)
 * 	\param[out] mpiDst_paL	Pointer to result (m limbs)
 *
 * Convert the MPI at \a mpiSrc_paL, having \a m limbs, into Montgomery format,
 * using the context at \a ctx_ps. The resulting MPI at \a mpiDst_paL will
 * have \a m valid limbs.
 *
 * If n and m differ, the most significant limb shall be zero. I.e.,
 * \a mpiSrc_paL needs to be encodable into \a n limbs.
 *
 * To actually compute the encode operation, call rba_BCL_PkC_MontyMULv01_EncodeRun()
 * one or more times.
 */
extern
void rba_BCL_PkC_MontyMULv01_EncodePrepare(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] );


/*!
 * \brief Actually convert MPI into internal format.
 * 	\param[in] ctx_ps		Pointer to valid context.
 * 	\param[in] mpiSrc_paL		Pointer to MPI in standard format (m limbs)
 * 	\param[in,out] mpiDst_paL	Pointer to result (m limbs)
 * 	\return #rba_BCL_RET_OK			Computation finished.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing, call again.
 *
 * Actually convert MPI into internal format. After successfully calling
 * rba_BCL_PkC_MontyMULv01_EncodePrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_MontyMULv01_EncodePrepare() and rba_BCL_PkC_MontyMULv01_EncodeRun()
 * shall be provided consistent parameters.
 */

extern
rba_BCL_Ret_t rba_BCL_PkC_MontyMULv01_EncodeRun(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] );
		


/*!
 * \brief Convert MPI into standard format.
 * 	\param[in] ctx_ps	Pointer to valid context.
 * 	\param[in] mpiSrc_paL	Pointer to MPI in internal format (m limbs)
 * 	\param[out] mpiDst_paL	Pointer to result (m limbs)
 *
 * Convert the MPI at \a mpiSrc_paL, having \a m limbs, from Montgomery format
 * into standard format, using the context at \a ctx_ps. The resulting MPI at
 * \a mpiDst_paL will have \a m valid limbs. That is, it is *not* guaranteed
 * that the MPI at \a mpiDst_paL fits into n limbs.
 *
 * To actually compute the decode operation, call rba_BCL_PkC_MontyMULv01_DecodeRun()
 * one or more times.
 */
extern
void rba_BCL_PkC_MontyMULv01_DecodePrepare(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] );


/*!
 * \brief Actually convert MPI into standard format.
 * 	\param[in] ctx_ps		Pointer to valid context.
 * 	\param[in] mpiSrc_paL		Pointer to MPI in internal format (m limbs)
 * 	\param[in,out] mpiDst_paL	Pointer to result (m limbs)
 * 	\return #rba_BCL_RET_OK			Computation finished.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing, call again.
 *
 * Actually convert MPI into standard format. After successfully calling
 * rba_BCL_PkC_MontyMULv01_DecodePrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_MontyMULv01_DecodePrepare() and rba_BCL_PkC_MontyMULv01_DecodeRun()
 * shall be provided consistent parameters.
 */

extern
rba_BCL_Ret_t rba_BCL_PkC_MontyMULv01_DecodeRun(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiSrc_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiDst_paL[] );



/*!
 * \brief Compute Montgomery multiplication based on CIOS method.
 * 	\param[in,out] ctx_ps	Pointer to valid Montgomery context.
 * 	\param[in] mpiX_paL		Pointer to first factor (m limbs).
 * 	\param[in] mpiY_paL		Pointer to second factor (m limbs).
 * 	\param[out] mpiP_paL	Pointer to result buffer (m limbs).
 *
 * Computate Montgomery multiplication P=XYR^{-1} (mod N), where the
 * N is the modulus, X and Y are the factors, and P is the result.
 *
 * Here, we use an optimised version of the CIOS method from [Koc96], further
 * modified to work without final reductions, using the bounds from [Wal02]:
 * We require 0 <= X, Y < 2N (stored in m limbs), and guarantee that the result
 * P is 0 <= P < 2N (stored in m limbs), i.e., fits the same bounds.
 * More precisely, it holds that XYR^{-1} <= P < N+XYR^{-1}.
 *
 * X and Y may be aliases, i.e., this routine can be used for squaring as well.
 *
 * To actually compute the multiplication operation, call rba_BCL_PkC_MontyMULv01_MulRun()
 * one or more times.
 *
 * [Wal02] assumes that R > 4N. If the top-most two bits of N are on a limb
 * boundary, an additional limb is needed (thus, m=n+1). Otherwise, the
 * operands have the same size than N (i.e., m=n).
 * This routine works for both cases, however, it may be optimised if one
 * wants to support only one of them: for m=n+1, the carry register regCLo_L
 * will always be zero (both in the multiplication and reduction loops).
 * For m=n, one might remove the special carry propagation routine at the end
 * of the reduction loop.
 */
extern
void rba_BCL_PkC_MontyMULv01_MulPrepare(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,

		/*@unused@*/ const rba_BCL_PkC_Mpi_Limb_t mpiX_paL[],
		/*@unused@*/ const rba_BCL_PkC_Mpi_Limb_t mpiY_paL[],

		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiP_paL[] );


/*!
 * \brief Actually compute multiplication.
 * 	\param[in,out] ctx_ps	Pointer to valid Montgomery context.
 * 	\param[in] mpiX_paL		Pointer to first factor (m limbs).
 * 	\param[in] mpiY_paL		Pointer to second factor (m limbs).
 * 	\param[out] mpiP_paL	Pointer to result buffer (m limbs).
 * 	\return #rba_BCL_RET_OK			Computation finished.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing, call again.
 *
 * Actually compute the multiplication. After successfully calling
 * rba_BCL_PkC_MontyMULv01_MulPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_MontyMULv01_MulPrepare() and rba_BCL_PkC_MontyMULv01_MulRun()
 * shall be provided consistent parameters.
 */

extern
rba_BCL_Ret_t rba_BCL_PkC_MontyMULv01_MulRun(
		rba_BCL_PkC_MontyMULv01_Ctx_st *ctx_ps,
		const rba_BCL_PkC_Mpi_Limb_t mpiX_paL[],
		const rba_BCL_PkC_Mpi_Limb_t mpiY_paL[],
		/*@out@*/ rba_BCL_PkC_Mpi_Limb_t mpiP_paL[] );
		


/*!
 * \brief Compute Montgomery squaring based on CIOS method.
 * 	\param[in,out] ctx_ps	Pointer to valid Montgomery context.
 * 	\param[in] mpiX_paL		Pointer to first factor (m limbs).
 * 	\param[out] mpiP_paL	Pointer to result buffer (m limbs).
 *
 * Start computation of Montgomery squaring P=X^2*R^{-1} (mod N), where
 * N is the modulus, X is the factor, and P is the result.
 *
 * To actually compute the squaring operation, call rba_BCL_PkC_MontyMULv01_SqrRun()
 * one or more times.
 */

#define rba_BCL_PkC_MontyMULv01_SqrPrepare(ctx_ps, mpiX_paL, mpiP_paL )				\
	rba_BCL_PkC_MontyMULv01_MulPrepare( (ctx_ps), (mpiX_paL), (mpiX_paL), (mpiP_paL))



/*!
 * \brief Actually compute Montgomery squaring based on CIOS method.
 * 	\param[in,out] ctx_ps	Pointer to valid Montgomery context.
 * 	\param[in] mpiX_paL		Pointer to first factor (m limbs).
 * 	\param[out] mpiP_paL	Pointer to result buffer (m limbs).
 * 	\return #rba_BCL_RET_OK			Computation finished.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing, call again.
 *
 * Actually compute the squaring. After successfully calling
 * rba_BCL_PkC_MontyMULv01_SqrPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * All calls to rba_BCL_PkC_MontyMULv01_SqrPrepare() and rba_BCL_PkC_MontyMULv01_SqrRun()
 * shall be provided consistent parameters.
 */

#define rba_BCL_PkC_MontyMULv01_SqrRun(ctx_ps, mpiX_paL, mpiP_paL )					\
	rba_BCL_PkC_MontyMULv01_MulRun( (ctx_ps), (mpiX_paL), (mpiX_paL), (mpiP_paL))


#define rba_BCL_PkC_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"


/************************************************************
 * Inline functions
 */





#endif /* RBA_BCL_PKC_MONTYMULV01_H */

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