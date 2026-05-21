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
 * $Name______:rba_BCL_Core_au32lib$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: au32lib.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Unsigned 32 Bit Integer Manipulation Library.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@de.bosch.com>
 *
 * This header file contains the declaration of functions
 * to manipulate arrays of uint32. This can be seen as a
 * kind of very simple multi-precision arithmetic.
 *
 * Furthermore, it will include the actual implementation
 * in core/au32lib_inl.h, which might be overridden by
 * a architecture-specific version.
 *
 * Where necessary, it is assumed that native byte order
 * is used in all #uint32 words, and that word order is
 * most-significant word first.
 */
#ifndef	RBA_BCL_CORE_AU32LIB_H
#define	RBA_BCL_CORE_AU32LIB_H

#include "rba_BCL_Core_common.h"

/************************************************************
 * Type definitions
 */

/************************************************************
 * C preprocessor definitions
 */

/************************************************************
 * Public declarations
 */

/*!
 * \brief Set #uint32 array to immediate word.
 *	\param[in] Num		Number of #uint32 words in \a Dst.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Word		Word to use.
 *
 * Set \a Num items of \a Dst to \a Num.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_SetI( const size_t Num, uint32 Dst[], const uint32 Word );


/*!
 * \brief Wipe #uint32 array.
 *	\param[in] Num		Number of #uint32 words in \a Dst.
 *	\param[out] Dst		Buffer for result.
 *
 * Set \a Num items of \a Dst to a fixed value. This implementation
 * may be protected by special means in the sense that it is
 * guaranteed that wiping actually occurs.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_Wipe( const size_t Num, uint32 Dst[] );


/*!
 * \brief Copy #uint32 array.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *
 * Copy \a Num #uint32 words from \a Src to \a Dst.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_Set( const size_t Num, uint32 Dst[], const uint32 Src[] );


/*!
 * \brief Compare #uint32 array.
 *	\param[in] Num		Number of #uint32 words in \a Src1 and \a Src2.
 *	\param[in] Src1		First operand.
 *	\param[in] Src2		Second operand.
 *	\return	#TRUE		If equal.
 *	\return #FALSE		If not equal.
 *
 * Compare \a Num items of \a Src1 and \a Src2. Return
 * #TRUE if \a Src1 and \a Src2 are equal, #FALSE otherwise.
 *
 * Important: The implementation of this functions has to be
 *   invariant of processed data, except its length.
 *
 */
LOCAL_INLINE
boolean rba_BCL_Core_Au32Lib_Eq( const size_t Num, const uint32 Src1[], const uint32 Src2[] );


/*!
 * \brief Exclusive-or #uint32 array.
 *	\param[in] Num		Number of #uint32 words in \a Dst,
 *				\a Src1 and \a Src2.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src1		First Operand. May be equal to \a Dst.
 *	\param[in] Src2		Second Operand.
 *
 * Exclusive-or \a Num items of \a Src1 and \a Src2 and
 * store result in \a Dst. The buffers may not overlap,
 * however, \a Dst and \a Src1 may point to the same location.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_Xor( const size_t Num, uint32 Dst[], const uint32 Src1[], const uint32 Src2[] );

/*!
 * \brief Exclusive-or constant to #uint32 array.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src1		First operand (#uint32 array), may be alias of \a Dst.
 *	\param[in] Src2		Second operand (#uint32 word).
 *
 * Exclusive-or \a Src2 to each of the \a Num #uint32 element of
 * \a Src1 and store result in \a Dst.
 *
 * \a Dst and \a Src1 may be aliased.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_XorI( const size_t Num, uint32 Dst[], const uint32 Src1[], const uint32 Src2 );


/*!
 * \brief Add #uint32 array.
 *	\param[in] Num		Number of #uint32 words in \a Dst,
 *				\a Src1 and \a Src2.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src1		First operand.
 *	\param[in] Src2		Second operand.
 *	\return			Carry.
 *
 * Add #uint32 array \a Src1 to \a Src2, store result
 * in \a Dst, and return carry.
 * The buffers may not overlap, however, \a Dst and \a Src1
 * may point to the same location.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_Add( const size_t Num, uint32 Dst[], const uint32 Src1[], const uint32 Src2[] );


/*!
 * \brief Add #uint32 to #uint32 array.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src1.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src1		First operand (#uint32 array).
 *	\param[in] Src2		Second operand (#uint32 word).
 *	\return			Carry.
 *
 * Add #uint32 array \a Src1 to \a Src2, an #uint32 word.
 * Store result in \a Dst and return carry.
 * \a Dst and \a Src1 may point to the same location.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_AddI( const size_t Num, uint32 Dst[], const uint32 Src1[], const uint32 Src2 );


/*!
 * \brief Add big-endian #uint32 array to big-endian #uint32 array.
 *	\param[in] opWords_l		Number of #uint32 words at \a dstBE_pau32,
 *								\a src1BE_pau32 and \a src2BE_pau32.
 *	\param[out] dstBE_pau32		Buffer for result (big endian).
 *	\param[in] src1BE_pau32		First operand (#uint32 array, big endian).
 *	\param[in] src2BE_pau32		Second operand (#uint32 array, big endian).
 *	\return	Carry (#uint32 word, native byte order)
 *
 * Add big-endian #uint32 array at \a src1BE_pau32 to big-endian #uint32 array
 * at \a src2BE_pau32. Store result at \a dstBE_pau32 and return carry.
 * \a dstBE_pau32 and \a src1_pau32 may point to the *same* location.
 *
 * Note the endianess of the involved parameters: while dst, src1 and src2 are
 * big-endian, carry is in native byte order.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_AddBE(
		const size_t opWords_l,
		uint32 dstBE_pau32[],
		const uint32 src1BE_pau32[],
		const uint32 src2BE_pau32[] );


/*!
 * \brief Add #uint32 to big-endian #uint32 array.
 *	\param[in] opWords_l		Number of #uint32 words at \a dstBE_pau32 and
 *								\a src1BE_pau32.
 *	\param[out] dstBE_pau32		Buffer for result (big endian).
 *	\param[in] src1BE_pau32		First operand (#uint32 array, big endian).
 *	\param[in] src2_u32			Second operand (#uint32 word, native byte order).
 *	\return	Carry (#uint32 word, native byte order)
 *
 * Add big-endian #uint32 array at \a src1BE_pau32 to \a src2_u32. Store result
 * at \a dstBE_pau32 and return carry.
 * \a dstBE_pau32 and \a src1_pau32 may point to the *same* location.
 *
 * Note the endianess of the involved parameters: while dst and src1 are big
 * endian, src2 and carry are in native byte order.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_AddBEI(
		const size_t opWords_l,
		uint32 dstBE_pau32[],
		const uint32 src1BE_pau32[],
		const uint32 src2_u32 );


/*!
 * \brief Subtract #uint32 from big-endian #uint32 array.
 *	\param[in] opWords_l		Number of #uint32 words at \a dstBE_pau32 and
 *								\a src1BE_pau32.
 *	\param[out] dstBE_pau32		Buffer for result (big endian).
 *	\param[in] src1BE_pau32		First operand (#uint32 array, big endian).
 *	\param[in] src2_u32			Second operand (#uint32 word, native byte order).
 *	\return	Borrow (#uint32 word, native byte order)
 *
 * Subtract \a src2_u32 from big-endian #uint32 array at \a src1BE_pau32. Store
 * result at \a dstBE_pau32 and return borrow.
 * \a dstBE_pau32 and \a src1_pau32 may point to the *same* location.
 *
 * Note the endianess of the involved parameters: while dst and src1 are big
 * endian, src2 and borrow are in native byte order.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_SubBEI(
		const size_t opWords_l,
		uint32 dstBE_pau32[],
		const uint32 src1BE_pau32[],
		const uint32 src2_u32 );


/*!
 * \brief Add #size_t to #uint32 array.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src1.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src1		First operand (#uint32 array).
 *	\param[in] Src2		Second operand (#size_t value).
 *	\return				Carry.
 *
 * Add #uint32 array \a Src1 to \a Src2, a #size_t value.
 * Store result in \a Dst and return carry.
 * \a Dst and \a Src1 may point to the same location.
 *
 * Important: This function will only work if #size_t is
 * 	either equivalent to #uint32 or #rba_BCL_uint64. If this is
 * 	not fulfilled, the result is undefined.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_AddL( const size_t Num, uint32 Dst[], const uint32 Src1[], const size_t Src2 );


/*!
 * \brief Compute #uint32 array modulo power of 2.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *	\param[in] Exp		Exponent.
 *
 * Reduce #uint32 array \a Src modulo 2^Exp and
 * store result in \a Dst.
 * \a Dst and \a Src may be the same buffer.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_Mod2E( const size_t Num, uint32 Dst[], const uint32 Src[], const size_t Exp );


/*!
 * \brief Shift left #uint32 array by one bit.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *	\return			Most-significant bit of \a Src.
 *
 * Shift the given #uint32 buffer \a Src by one bit to
 * the left. Following our convention for word and byte order,
 * this is equivalent to multication by two.
 * The result of will be stored in \a Dst, which may be the
 * same buffer as \a Src.
 *
 * The most significant bit of \a Src will be returned.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_Shl1( const size_t Num, uint32 Dst[], const uint32 Src[] );


/*!
 * \brief Shift right #uint32 array by one bit.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *	\return			Least-significant bit of \a Src.
 *
 * Shift the given #uint32 buffer \a Src by one bit to
 * the right. Following our convention for word and byte order,
 * this is equivalent to division by two.
 * The result of \a BufLen items will be stored in \a Dst,
 * which may be the same buffer as \a Src.
 *
 * The least significant bit of \a Src will be returned.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_Shr1( const size_t Num, uint32 Dst[], const uint32 Src[] );

/*!
 * \brief Swap byte order in given #uint32 array.
 *  \param[in] Num      Number of words in \a Dst and \a Src.
 *  \param[out] Dst     Buffer for result.
 *  \param[in] Src      Source buffer.
 *
 * Swap the byte order in \a Src and store result
 * in \a Dst. Word order will remain unchanged.
 * \a Dst and \a Src may be the same buffer.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_SwapB( const size_t Num, uint32 Dst[], const uint32 Src[] );

/*!
 * \brief Convert big-endian #uint32 array to host byte order.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *
 * Convert the #uint32 array \a Src, given in big-endian byte order
 * to host order. Word order will remain unchanged and the result
 * will be stored in \a Dst.
 * \a Dst and \a Src may be the same buffer.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_B2H( const size_t Num, uint32 Dst[], const uint32 Src[] );


/*!
 * \brief Convert little-endian #uint32 array to host byte order.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *
 * Convert the #uint32 array \a Src, given in little-endian byte order
 * to host order. Word order will remain unchanged and the result
 * will be stored in \a Dst.
 * \a Dst and \a Src may be the same buffer.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_L2H( const size_t Num, uint32 Dst[], const uint32 Src[] );


/*!
 * \brief Convert host-byte-order #uint32 array to big endian.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *
 * Convert the #uint32 array \a Src, given in host byte order
 * to big-endian. Word order will remain unchanged and the result
 * will be stored in \a Dst.
 * \a Dst and \a Src may be the same buffer.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_H2B( const size_t Num, uint32 Dst[], const uint32 Src[] );


/*!
 * \brief Convert host-byte-order #uint32 array to little endian.
 *	\param[in] Num		Number of #uint32 words in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *
 * Convert the #uint32 array \a Src, given in host byte order
 * to little-endian. Word order will remain unchanged and the result
 * will be stored in \a Dst.
 * \a Dst and \a Src may be the same buffer.
 */
LOCAL_INLINE
void rba_BCL_Core_Au32Lib_H2L( const size_t Num, uint32 Dst[], const uint32 Src[] );


/************************************************************
 * Inline functions
 */

#include "rba_BCL_Core_au32lib_inl.h"


#endif /* RBA_BCL_CORE_AU32LIB_H */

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