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
 * $Name______:rba_BCL_Pkc_MontyMULv0x$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: MontyMULv0x.h 151 2014-10-28 15:27:32Z fgrehl $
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
 *
 * This header file shall not be used directly. Use one of the variants in this
 * class instead.
 */
#ifndef RBA_BCL_PKC_MONTYMULV0X_H
#define RBA_BCL_PKC_MONTYMULV0X_H

#include "rba_BCL_Pkc_mpi.h"


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Number of full-size MPIs needed for #rba_BCL_PkC_MontyMULv0x_ModulusCtx_st.
 *
 * This define holds the number of full-size MPIs needed to back the MPI
 * pointers in #rba_BCL_PkC_MontyMULv0x_ModulusCtx_st.
 *
 * Here, we need two MPIs:
 * 	- one for the modulus at \a mpiN_paL
 * 	- one for the constant RR at \a mpiRR_paL.
 */
#define rba_BCL_PkC_MontyMULv0x_MODULUSCTX_MPI_SPACES	2


/************************************************************
 * Type definitions
 */

/*!
 * \brief Modulus context type for Montgomery arithmetic v0x.
 *
 * This context type encapsulates parameters and pointers to parameters that
 * are commonly needed by Montgomery arithmetic routines v0x and depend on the
 * modulus (and the used arithmetci) only.
 * E.g. constants needed for the conversion, and computations involving modulo
 * reductions such as multiplication and exponentiation.
 *
 * This type is handy if these parameters are pre-computed and can be referenced
 * easily.
 *
 * It does however *not* actually store any MPI.
 */
typedef struct rba_BCL_PkC_MontyMULv0x_ModulusCtx_s
{
	rba_BCL_PkC_Mpi_Limb_t *mpiN_paL;		/*!< Modulus N (n limbs) */
	rba_BCL_PkC_Mpi_Limb_t *mpiRR_paL;		/*!< R^2 mod N (m limbs) */
	rba_BCL_PkC_Mpi_Limb_t rnDash_L;		/*!< -N^{-1} mod r */
	uint16 n_u16;					/*!< Size of modulus, in limbs */
	uint16 m_u16;					/*!< Size of intermediates, in limbs */
} rba_BCL_PkC_MontyMULv0x_ModulusCtx_st;



/************************************************************
 * Public declarations
 */

#define rba_BCL_PkC_START_SEC_CODE
#include "rba_BCL_Core_MemMap.h"   

/*!
 * \brief Initialise modulus context from modulus.
 * 	\param[out] modulusCtx_ps	Pointer to modulus context.
 * 	\param[in] mMax_u16			Maximum number of limbs per full-size MPI.
 * 	\param[in] modulusLen_l		Length of modulus at \a modulus_pau8, in bytes.
 * 	\param[in] modulus_pau8		Pointer to modulus.
 * 	\param mpiBuf_paL			Pointer to MPI backing memory. Needs to be able
 * 								to hold #rba_BCL_PkC_MontyMULv0x_MODULUSCTX_MPI_SPACES
 * 								full-size MPIs of \a mMax_u16 limbs.
 * 	\return #rba_BCL_RET_OK				On success.
 * 	\return #rba_BCL_ERR_INPUT_LEN	Error: modulus too large.
 *
 * Use the modulus at \a modulus_pau8, having length \a modulusLen_l, to
 * initialise the modulus context at \a modulusCtx_ps. As the modulus context
 * does not hold any MPI storage, only references, the caller has to provide
 * the maximum number of limbs that has been allocated for any full-size MPI,
 * \a mMax_u16. The MPI backing for the MPIs referenced in \a modulusCtx_ps
 * will use the buffer at \a mpiBuf_paL, which needs to be able to hold
 * #rba_BCL_PkC_MontyMULv0x_MODULUSCTX_MPI_SPACES full-size MPIs of \a mMax_u16 limbs.
 *
 * More precisely, this function will store and compute the MPI pointers in the
 * modulus context (backing at \a mpiBuf_paL), fill in the fields \a m_u16 and
 * \a n_u16, and set the value of \a mpiN_paL. \a mpiN_paL will have \a mMax_u16
 * valid limbs, even if a smaller number of limbs is needed to encode it.
 * The values at \a mpiRR_paL and the value of \a rnDash_L need to be computed
 * in a different function.
 *
 * Here, it is assumed that the modulus is stored as an octet string as an
 * unsigned integer, byte-wise, most-significant byte first.
 *
 * 	- If the initialisation is successful, #rba_BCL_RET_OK will be returned.
 * 	- If the number encoded at \a modulus_pau8 does not fit into the MPI,
 * 	  #rba_BCL_ERR_INPUT_LEN will be returned and the call has failed.
 */
extern
rba_BCL_Ret_t rba_BCL_PkC_MontyMULv0x_InitModulusCtx(
		/*@partial@*/ rba_BCL_PkC_MontyMULv0x_ModulusCtx_st *modulusCtx_ps,
		const uint16 mMax_u16,
		const size_t modulusLen_l,
		const uint8 modulus_pau8[],
		rba_BCL_PkC_Mpi_Limb_t mpiBuf_paL[] );

#define rba_BCL_PkC_STOP_SEC_CODE
#include "rba_BCL_Core_MemMap.h"  		


#endif /* RBA_BCL_PKC_MONTYMULV0X_H */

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