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
 * $Name______:rba_BCL_Pkc_GigaEXPv1101$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/











































































































































/*****************************************************************
 * $Id: df6088e4fe82496a74283e487a839c7af46ac970 $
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
 * 	  limbs.
 *	- We currently only support an init function that accepts the modulus as
 *	  octet string. Future variants may also support passing a modulus context
 *	  itself, e.g., stored in flash.
 */
#ifndef RBA_BCL_PKC_GigaEXPv1101_H
#define RBA_BCL_PKC_GigaEXPv1101_H

#include "rba_BCL_Pkc_MontyMULv01.h"


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Number of temporary MPI spaces needed.
 *
 * This define shows the number of full-size GIGA MPIs needed for temporary
 * storage. Each space shall have at least #rba_BCL_PkC_Mpi_LIMBS_PER_GIGA limbs.
 */
#define rba_BCL_PkC_GigaEXPv1101_TMP_MPI_SPACES (2 + rba_BCL_PkC_MontyMULv01_TMP_MPI_SPACES)


/************************************************************
 * Type definitions
 */

/*!
 * \brief Context type for GigaEXPv1101.
 *
 * This context type encapsulates the state needed for all functions in this
 * module, including the necessary MPI backing store for the modulus and
 * constants computed based on it.
 * However, storage for temporary MPIs is not included and needs to be passed
 * in via rba_BCL_PkC_GigaEXPv1101_InitPrepare().
 */
typedef struct rba_BCL_PkC_GigaEXPv1101_Ctx_s
{
	rba_BCL_PkC_Mpi_Limb_t *mpiTmpBuf_paL;				/*!< Pointer to working regs */
	rba_BCL_PkC_MontyMULv01_Ctx_st mulCtx_s;			/*!< Multiplication context */
	rba_BCL_PkC_MontyMULv0x_ModulusCtx_st modulusCtx_s;	/*!< Modulus context */
	rba_BCL_PkC_Mpi_Limb_t mpiBuf_aL[
        rba_BCL_PkC_Mpi_LIMBS_PER_GIGA * rba_BCL_PkC_MontyMULv0x_MODULUSCTX_MPI_SPACES];
											/*!< MPI backing for multiplication
											 * context, including modulus
											 * context. */
	uint16 expBitNo_u16;				/*!< Slicing: Index of current exponent
												bit */
	uint8 state_u8;						/*!< Slicing: Current state */
} rba_BCL_PkC_GigaEXPv1101_Ctx_st;


/************************************************************
 * Public declarations
 */
 
#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   

/*!
 * \brief Initialise GigaEXPv1101 context.
 * 	\param[out] ctx_ps		Pointer to context struct.
 * 	\param mpiTmpBuf_paL	Pointer to temporary registers.
 * 	\param[in] modulusLen_l	Length of modulus at \a modulus_pau8, in bytes.
 * 	\param[in] modulus_pau8	Pointer to buffer holding the modulus.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INPUT_LEN	On error: modulus too large.
 *
 * Initialise the GigaEXPv1101 context at \a ctx_ps for use with the modulus at
 * \a modulus_pau8. This will involve computing constants needed for all
 * operations involving the modulus. After successful initialisation, the
 * resulting context may be used for rba_BCL_PkC_GigaEXPv1101_PowPrepare().
 *
 * The modulus at \a modulus_pau8 shall be encoded in \a modulusLen_l bytes,
 * most-significant byte first.
 *
 * The temporary buffer at \a mpiTmpBuf_paL will be used to store temporary
 * results. It shall have at least  #rba_BCL_PkC_GigaEXPv1101_TMP_MPI_SPACES GIGA MPI
 * spaces, where each space is #rba_BCL_PkC_Mpi_LIMBS_PER_GIGA limbs long.
 * This buffer will only be used while in a function call, and may be changed
 * by the caller when not in any GigaEXPv1101 call.
 *
 * 	- If the number encoded at \a modulus_pau8 does not fit into the MPI,
 * 	  #rba_BCL_ERR_INPUT_LEN will be returned and the call has failed.
 * 	- Returns #rba_BCL_RET_OK on success. The context buffer may now be used in all
 * 	  other GigaEXPv1101 functions, using the same modulus.
 *
 * To actually compute the initialisation, call this function once, followed
 * by one or more calls rba_BCL_PkC_GigaEXPv1101_InitRun().
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_GigaEXPv1101_InitPrepare(
		/*@out@*/ rba_BCL_PkC_GigaEXPv1101_Ctx_st *ctx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[],
		const size_t modulusLen_l,
		const uint8 modulus_pau8[] );


/*!
 * \brief Actually initialise GigaEXPv1101 context.
 * 	\param[out] ctx_ps		Pointer to context struct.
 * 	\param mpiTmpBuf_paL	Pointer to temporary registers.
 * 	\param[in] modulusLen_l	Length of modulus at \a modulus_pau8, in bytes.
 * 	\param[in] modulus_pau8	Pointer to buffer holding the modulus.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing, call again.
 * 	\return #rba_BCL_ERR_STATE	Error: in wrong state for this call.
 *
 * Actually initialise context. After successfully calling
 * rba_BCL_PkC_GigaEXPv1101_InitPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * 	- If initialisation is successfully done, returns #rba_BCL_RET_OK. The caller may
 * 	  now proceed using rba_BCL_PkC_GigaEXPv1101_PowPrepare().
 * 	- If initialisation is still ongoing, returns #rba_BCL_RET_AGAIN. The caller needs
 * 	  to call this function again.
 * 	- If being called in the wrong state, it will return #rba_BCL_ERR_STATE, and the
 * 	  caller needs to start over again with a call to
 * 	  rba_BCL_PkC_GigaEXPv1101_InitPrepare().
 *
 * All calls to rba_BCL_PkC_GigaEXPv1101_InitPrepare() and rba_BCL_PkC_GigaEXPv1101_InitRun()
 * shall be provided consistent parameters.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_GigaEXPv1101_InitRun(
		/*@partial@*/ rba_BCL_PkC_GigaEXPv1101_Ctx_st *ctx_ps,
		rba_BCL_PkC_Mpi_Limb_t mpiTmpBuf_paL[],
		const size_t modulusLen_l,
		const uint8 modulus_pau8[] );


/*!
 * \brief Compute GIGA exponentiation.
 * 	\param[in,out] ctx_ps		Pointer to valid context.
 * 	\param[in] exponentLen_l	Exponent length, in bytes.
 * 	\param[in] exponent_pau8	Pointer to exponent, of length \a exponentLen_l.
 * 	\param[in] base_paL			Pointer to base MPI, a valid GIGA MPI.
 * 	\param[out] power_paL		Pointer to result MPI, an allocated GIGA MPI.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INPUT_LEN	On error: 0 <= base < N not fulfilled.
 * 	\return #rba_BCL_ERR_STATE		On error: in wrong state for this call.
 *
 * Compute the power of base to exponent, using the Montgomery Ladder
 * technique. I.e., at the successful end of this routine, the MPI at
 * \a power_paL will hold the result of the computation base^exponent mod N,
 * where N is the modulus set in rba_BCL_PkC_GigaEXPv1101_Init().
 *
 * Both base and power need to be full GIGA MPIs, even if the number could be
 * encoded in less limbs. Furthermore, the base needs to be in the range
 * 0 <= base < N, where N is the modulus. The result will also be in this range.
 *
 * \a base_paL and \a power_paL may be aliases.
 *
 * The exponent is interpreted most-significant bit first. I.e.,
 * \a exponent_pau8[0] refers to the most-significant byte.
 *
 * The execution of this routine may be vulnerable to differential power
 * analysis (DPA) attacks. Thus, the user should take care to prevent such
 * attacks, for example to limit the allowed computations per minute or to
 * harden the device against physical attacks in general.
 *
 * 	- Returns #rba_BCL_RET_OK on success. The MPI at \a power_paL contains the expected
 * 	  result in a GIGA MPI.
 * 	- Returns #rba_BCL_ERR_INPUT_LEN if the provided base is out of range, i.e.,
 * 	  if base >= N. The call has failed and the result is undefined.
 * 	- If being called in a wrong state, it will return #rba_BCL_ERR_STATE, and the
 * 	  caller needs to start over again with a call to
 * 	  rba_BCL_PkC_GigaEXPv1101_InitPrepare().
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_GigaEXPv1101_PowPrepare(
		rba_BCL_PkC_GigaEXPv1101_Ctx_st *ctx_ps,
		const size_t exponentLen_l,
		const uint8 exponent_pau8[],
		const rba_BCL_PkC_Mpi_Limb_t base_paL[],
		rba_BCL_PkC_Mpi_Limb_t power_paL[] );


/*!
 * \brief Actually compute GIGA exponentiation.
 * 	\param[in,out] ctx_ps		Pointer to valid context.
 * 	\param[in] exponentLen_l	Exponent length, in bytes.
 * 	\param[in] exponent_pau8	Pointer to exponent, of length \a exponentLen_l.
 * 	\param[in] base_paL			Pointer to base MPI, a valid GIGA MPI.
 * 	\param[out] power_paL		Pointer to result MPI, an allocated GIGA MPI.
 * 	\return #rba_BCL_RET_OK			On success.
 * 	\return #rba_BCL_RET_AGAIN		Computation ongoing, call again.
 * 	\return #rba_BCL_ERR_STATE	Error: in wrong state for this call.
 *
 * Actually compute the exponentiation. After successfully calling
 * rba_BCL_PkC_GigaEXPv1101_PowPrepare(), call this function one or more times until it
 * returns #rba_BCL_RET_OK.
 *
 * 	- If exponentiation is finished successfully done, returns #rba_BCL_RET_OK. The
 * 	  caller may now use the result at \a power_paL, and start over with a new
 * 	  call to rba_BCL_PkC_GigaEXPv1101_PowPrepare().
 * 	- If exponentiation is still ongoing, returns #rba_BCL_RET_AGAIN. The caller needs
 * 	  to call this function again.
 * 	- If being called in the wrong state, it will return #rba_BCL_ERR_STATE, and the
 * 	  caller needs to start over again with a call to
 * 	  rba_BCL_PkC_GigaEXPv1101_InitPrepare().
 *
 * All calls to rba_BCL_PkC_GigaEXPv1101_PowPrepare() and rba_BCL_PkC_GigaEXPv1101_PowRun()
 * shall be provided consistent parameters.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_GigaEXPv1101_PowRun(
		rba_BCL_PkC_GigaEXPv1101_Ctx_st *ctx_ps,
		const size_t exponentLen_l,
		const uint8 exponent_pau8[],
		const rba_BCL_PkC_Mpi_Limb_t base_paL[],
		rba_BCL_PkC_Mpi_Limb_t power_paL[] );

#define rba_BCL_PkC_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  		

#endif /* RBA_BCL_PKC_GigaEXPv1101_H */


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