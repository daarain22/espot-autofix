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
 * $Name______:rba_BCL_Pkc_spi_asm$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: spi_asm.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Single-precision arithmetic, in C.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This file contains a number of preprocessor macros for single-precision
 * operations, currently used in Montgomery arithmetic routines.
 * For performance reasons, all architectures should add there own (assembly)
 * implementations and override these exemplary routines.
 *
 * These functions are private. However, we have to put them into include/pkc
 * to make architecture-based overriding possible.
 */
#ifndef RBA_BCL_PKC_SPI_ASM_H
#define RBA_BCL_PKC_SPI_ASM_H

#include "rba_BCL_Pkc_mpi.h"


/************************************************************
 * Type definitions
 */


/************************************************************
 * C preprocessor definitions
 */

/*!
 * \brief Prepare for the use macros.
 *
 * This macro shall be included before using any of the other functions,
 * i.e., to reserve registers and such. Furthermore, it needs to be placed after
 * all variables in the scope have been declared.
 */
/* Use empty block to tell MISRA-C checker that this is not typedef-alike */
#define rba_BCL_PkC_Spi_PREPARE()													\
	rba_BCL_PkC_Mpi_DoubleLimb_t _tmp_DL;											\
	do {																	\
	} while(FALSE)


/*!
 * \brief Extract lower limb from double limb.
 *
 * I.e., set \a regTL_L to TL from (TH:TL).
 */
#define rba_BCL_PkC_Spi_LO( regT_DL, regTL_L )										\
	do {																	\
		(regTL_L) = (rba_BCL_PkC_Mpi_Limb_t)(regT_DL);								\
	} while(FALSE)


/*!
 * \brief Extract higher limb from double limb.
 *
 * I.e., set \a regTH_L to TH from (TH:TL).
 */
#define rba_BCL_PkC_Spi_HI( regT_DL, regTH_L )										\
	do {																	\
		(regTH_L) = (rba_BCL_PkC_Mpi_Limb_t)((regT_DL) >> rba_BCL_PkC_Mpi_BITS_PER_LIMB);	\
	} while(FALSE)


/*!
 * \brief Compute (PH:--) = A*B+C
 *
 * Macro to compute the most-significant half of A*B+C.
 * Use temporary double limb _tmp_DL.
 */
#define rba_BCL_PkC_Spi_MAD_HI( regA_L, regB_L, regC_L, regPH_L )					\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regA_L) * (regB_L);				\
		_tmp_DL += (rba_BCL_PkC_Mpi_DoubleLimb_t)(regC_L);							\
		rba_BCL_PkC_Spi_HI(_tmp_DL, (regPH_L));										\
	} while(FALSE)


/*!
 * \brief Compute (PH:PL) = A*B+C
 *
 * Macro to compute (PH:PL) = A*B+C.
 * Use temporary double limb _tmp_DL.
 */
#define rba_BCL_PkC_Spi_MAD( regA_L, regB_L, regC_L, regPH_L, regPL_L)				\
	do {																	\
		rba_BCL_PkC_Spi_MAD_HI( (regA_L), (regB_L), (regC_L), (regPH_L));			\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regPL_L));										\
	} while(FALSE)


/*!
 * \brief Compute (PH:PL) = A*B+C+D
 *
 * Macro to compute (PH:PL) = A*B+C+D.
 * Use temporary double limb _tmp_DL.
 */
#define rba_BCL_PkC_Spi_MAD2( regA_L, regB_L, regC_L, regD_L, regPH_L, regPL_L )	\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regA_L) * (regB_L);				\
		_tmp_DL += (rba_BCL_PkC_Mpi_DoubleLimb_t)(regC_L);							\
		_tmp_DL += (rba_BCL_PkC_Mpi_DoubleLimb_t)(regD_L);							\
		rba_BCL_PkC_Spi_HI(_tmp_DL, (regPH_L));										\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regPL_L));										\
	} while (FALSE)


/*!
 * \brief Compute (--:PL) = A*B.
 *
 * Macro to compute the least-significant half of A*B.
 */
#define rba_BCL_PkC_Spi_MUL_LO( regA_L, regB_L, regPL_L )							\
	do {																	\
		(regPL_L) = (regA_L)*(regB_L);										\
	} while(FALSE)

/*!
 * \brief Add S with M, store in D and update carry.
 *
 * Add single-limb S with M, and store lower limb of result in D.
 * Remember carry in temporary double limb _tmp_DL, i.e.,
 * (c, D) = M+S
 */
#define rba_BCL_PkC_Spi_ADD( regM_L, regS_L, regD_L)								\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regM_L) + (regS_L);				\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regD_L));										\
		_tmp_DL = _tmp_DL >> rba_BCL_PkC_Mpi_BITS_PER_LIMB;							\
	} while(FALSE)

/*!
 * \brief Add S and carry with M, store in D and update carry.
 *
 * Add single-limb S and carry from M, and store lower limb of result
 * in D. The carry is assumed to be stored in _tmp_DL, e.g. as a
 * result from a previous rba_BCL_PkC_Spi_ADD() call.
 * Remember carry in temporary double limb _tmp_DL, i.e.,
 * (c, D) = M+S+c
 */
#define rba_BCL_PkC_Spi_ADDC( regM_L, regS_L, regD_L)								\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regM_L) + (regS_L) + _tmp_DL;		\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regD_L));										\
		_tmp_DL = _tmp_DL >> rba_BCL_PkC_Mpi_BITS_PER_LIMB;							\
	} while(FALSE)

/*!
 * \brief Add intermediate S and carry with M, store in D and update carry.
 *
 * Add intermediate S and carry from M, and store lower limb of result
 * in D. The carry is assumed to be stored in _tmp_DL, e.g. as a
 * result from a previous rba_BCL_PkC_Spi_ADD() call.
 * Remember carry in temporary double limb _tmp_DL, i.e.,
 * (c, D) = M+S+c
 */
#define rba_BCL_PkC_Spi_ADDCI( regM_L, immS_L, regD_L)								\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regM_L) + (immS_L) + _tmp_DL;		\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regD_L));										\
		_tmp_DL = _tmp_DL >> rba_BCL_PkC_Mpi_BITS_PER_LIMB;							\
	} while(FALSE)

/*!
 * \brief Compute (SH:SL) = A+(BH:BL)
 *
 * Add single-limb A to double-limb B and return double-limb result.
 *
 * Use temporary double limb _tmp_DL.
 */
#define rba_BCL_PkC_Spi_ADD2( regA_L, regBH_L, regBL_L, regSH_L, regSL_L)			\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regA_L) + (regBL_L);				\
		rba_BCL_PkC_Spi_HI(_tmp_DL, (regSL_L));										\
		(regSH_L) = (regSL_L) + (regBH_L);									\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regSL_L));										\
	} while(FALSE)


/*!
 * \brief Compute (SH:SL) = A+(BH:BL), where BH is an immediate.
 *
 * Add single-limb A to double-limb B and return double-limb result.
 * Different to rba_BCL_PkC_Spi_ADD2(), \a BH is an immediate value.
 *
 * Use temporary double limb _tmp_DL.
 */
#define rba_BCL_PkC_Spi_ADD2I( regA_L, immBH_L, regBL_L, regSH_L, regSL_L)			\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regA_L) + (regBL_L);				\
		rba_BCL_PkC_Spi_HI(_tmp_DL, (regSH_L));										\
		(regSH_L) += (immBH_L);												\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regSL_L));										\
	} while(FALSE)


/*!
 * \brief Subtract S from M, store in D and update carry.
 *
 * Subtract single-limb S from M, and store lower limb of result in D.
 * Remember carry in temporary double limb _tmp_DL, i.e.,
 * (c, D) = M-S
 */
#define rba_BCL_PkC_Spi_SUB( regM_L, regS_L, regD_L)								\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regM_L) - (regS_L);				\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regD_L));										\
		_tmp_DL = _tmp_DL >> (rba_BCL_PkC_Mpi_BITS_PER_DOUBLELIMB-1);				\
	} while(FALSE)


/*!
 * \brief Subtract S and carry from M, store in D and update carry.
 *
 * Subtract single-limb S and carry from M, and store lower limb of result
 * in D.
 * Remember carry in temporary double limb _tmp_DL, i.e.,
 * (c, D) = M-S-c
 */
#define rba_BCL_PkC_Spi_SUBC( regM_L, regS_L, regD_L)								\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regM_L) - (regS_L) - _tmp_DL;		\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regD_L));										\
		_tmp_DL = _tmp_DL >> (rba_BCL_PkC_Mpi_BITS_PER_DOUBLELIMB-1);				\
	} while(FALSE)


/*!
 * \brief Logical shift left A by 1 bit, store in S and update carry.
 *
 * Shift left A by 1 bit, and store lower limb of result in S.
 * Remember carry in temporary double limb _tmp_DL, i.e.,
 * (c, S) = A << 1.
 */
#define rba_BCL_PkC_Spi_LSL( regA_L, regS_L)										\
	do {																	\
		_tmp_DL = (rba_BCL_PkC_Mpi_DoubleLimb_t)(regA_L) << 1;						\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regS_L));										\
		_tmp_DL = _tmp_DL >> rba_BCL_PkC_Mpi_BITS_PER_LIMB;							\
	} while(FALSE)


/*!
 * \brief Logical shift left A by 1 bit, add carry, store in S and update carry.
 *
 * Shift left A by 1 bit, add carry, and store lower limb of result in S.
 * Remember carry in temporary double limb _tmp_DL, i.e.,
 * (c, S) = (A << 1) | c.
 */
#define rba_BCL_PkC_Spi_LSLC( regA_L, regS_L)										\
	do {																	\
		_tmp_DL += (rba_BCL_PkC_Mpi_DoubleLimb_t)(regA_L) << 1;						\
		rba_BCL_PkC_Spi_LO(_tmp_DL, (regS_L));										\
		_tmp_DL = _tmp_DL >> rba_BCL_PkC_Mpi_BITS_PER_LIMB;							\
	} while(FALSE)


/*!
 * \brief Logical shift right A by 1 bit, store in S and update carry.
 *
 * Shift right A by 1 bit, and store lower limb of result in S.
 * Remember carry in temporary double limb _tmp_DL, i.e.,
 * c = A &1; S = A >> 1.
 */
#define rba_BCL_PkC_Spi_LSR( regA_L, regS_L)										\
	do {																	\
		_tmp_DL  = (regA_L) & 1U;											\
		(regS_L) = (regA_L) >> 1;											\
	} while(FALSE)


/*!
 * \brief Logical shift right A by 1 bit, add carry, store in S and update carry.
 *
 * Shift right A by 1 bit, add carry, and store lower limb of result in S.
 * Remember carry in temporary double limb _tmp_DL, i.e.,
 * c = A &1, S = (A << 1) | c.
 */
#define rba_BCL_PkC_Spi_LSRC( regA_L, regS_L)										\
	do {																	\
		_tmp_DL <<= rba_BCL_PkC_Mpi_BITS_PER_LIMB;									\
		_tmp_DL += (regA_L);												\
		rba_BCL_PkC_Spi_LO((_tmp_DL >> 1), (regS_L));								\
		_tmp_DL &= 1U;														\
	} while(FALSE)


/*!
 * \brief Get current carry as limb.
 *
 * Set \a regC_L to current carry value.
 */
#define rba_BCL_PkC_Spi_CARRY(regC_L)	rba_BCL_PkC_Spi_LO(_tmp_DL, (regC_L))


/************************************************************
 * Public declarations
 */


#endif /* RBA_BCL_PKC_SPI_ASM_H */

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
