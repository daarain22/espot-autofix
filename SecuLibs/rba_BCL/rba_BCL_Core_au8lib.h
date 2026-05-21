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
 * $Name______:rba_BCL_Core_au8lib$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: au8lib.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Unsigned 8 Bit Integer Manipulation Library.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@de.bosch.com>
 *
 * This header file contains the declaration of functions
 * to manipulate arrays of uint8.
 *
 * Furthermore, it will include the actual implementation
 * in core/au8lib_inl.h, which might be overridden by
 * a architecture-specific version.
 *
 * Where necessary, it is assumed that byte order is
 * most-significant byte first.
 */
#ifndef	RBA_BCL_CORE_AU8LIB_H
#define	RBA_BCL_CORE_AU8LIB_H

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
 * \brief Shift left #uint8 array by one bit.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *	\param[in] BufLen	Length of \a Dst and \a Src in bytes.
 *	\return			Most-significant bit of \a Src.
 *
 * Shift the given #uint8 buffer \a Src with length
 * \a BufLen bytes by one bit to the left, i.e.,
 * multiply by two. We assume that the most-significant
 * byte of both \a Src and \a Dst is the first byte.
 * The result of size \a BufLen will be stored in \a Dst,
 * which may be the same buffer as \a Src.
 *
 * The most significant bit of \a Src will be returned.
 */
LOCAL_INLINE
uint8 rba_BCL_Core_Au8Lib_Shl1( const size_t BufLen, uint8 Dst[], const uint8 Src[] );


/*!
 * \brief Shift right #uint8 array by one bit.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *	\param[in] BufLen	Length of \a Dst and \a Src in bytes.
 *	\return			Least-significant bit of \a Src.
 *
 * Shift the given #uint8 buffer \a Src with length
 * \a BufLen bytes by one bit to the right, i.e.,
 * divide by two. We assume that the most-significant
 * byte of both \a Src and \a Dst is the first byte.
 * The result of size \a BufLen will be stored in \a Dst,
 * which may be the same buffer as \a Src.
 *
 * The least-significant bit of \a Src will be returned.
 */
LOCAL_INLINE
uint8 rba_BCL_Core_Au8Lib_Shr1( const size_t BufLen, uint8 Dst[], const uint8 Src[] );


/*!
 * \brief Set #uint8 array to immediate.
 *	\param[in] BufLen		Number of #uint8 in \a Dst.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] value		Immediate to use.
 *
 * Set \a BufLen items of \a Dst to \a Num.
 */
LOCAL_INLINE
void rba_BCL_Core_Au8Lib_SetI( const size_t BufLen, uint8 Dst[], const uint8 value );


/*!
 * \brief Copy #uint8 array.
 *	\param[in] BufLen		Number of #uint8 in \a Dst and \a Src.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *
 * Copy \a BufLen #uint8 from \a Src to \a Dst.
 */
LOCAL_INLINE
void rba_BCL_Core_Au8Lib_Set( const size_t BufLen, uint8 Dst[], const uint8 Src[] );


/*!
 * \brief XOR #uint8 array.
 *	\param[in] BufLen	Number of #uint8 in \a Dst, \a Src1 and \a Src2.
 *	\param[out] Dst		Buffer for result
 *	\param[in] Src1		First operand.
 *	\param[in] Src2		Second operand.
 *
 * Exclusive-or all bytes in \a Src1 with the corresponding
 * bytes in \a Src2 and store result in \a Dst.
 *
 * \a Dst and \a Src1 may be aliased.
 */
LOCAL_INLINE
void rba_BCL_Core_Au8Lib_Xor( const size_t BufLen, uint8 Dst[], const uint8 Src1[], const uint8 Src2[] );


/*!
 * \brief Compare #uint8 array.
 *	\param[in] BufLen	Number of #uint8 in \a Src1 and \a Src2.
 *	\param[in] Src1		First operand.
 *	\param[in] Src2		Second operand.
 *	\return	-1			Iff Src1 < Src2.
 *	\return	0			Iff Src1 == Src2.
 *	\return	1			Iff Src1 > Src2.
 *
 * Compare \a BufLen items of \a Src1 and \a Src2 element-wise
 * first-byte most significant.
 *
 * Important: The implementation of this functions has to be
 *   invariant of processed data, except its length.
 */
LOCAL_INLINE
int rba_BCL_Core_Au8Lib_Cmp( const size_t BufLen, const uint8 Src1[], const uint8 Src2[] );


/*!
 * \brief Compare #uint8 array to #uint8.
 *	\param[in] BufLen	Number of #uint8 in \a Src1.
 *	\param[in] Src1		First operand.
 *	\param[in] Src2		Second operand.
 *	\return	-1			Iff Src1 < Src2.
 *	\return	0			Iff Src1 == Src2.
 *	\return	1			Iff Src1 > Src2.
 *
 * Compare \a BufLen items of \a Src1 and \a Src2 (padded with zeros)
 * element-wise first-byte most significant.
 *
 * Important: The implementation of this functions has to be invariant of
 * 	processed data, except its length.
 */
LOCAL_INLINE
int rba_BCL_Core_Au8Lib_CmpI( const size_t BufLen, const uint8 Src1[], const uint8 Src2 );


/*!
 * \brief Extract bit from #uint8 array.
 * 	\param[in] bitNo	Index of bit to extract.
 * 	\param[in] Src		Array to extract bit from.
 * 	\return				\a bitNo-th bit of \a Src as #uint8.
 *
 * Extract the \a bitNo-th bit of the #uint8 array at \a Src, where counting
 * starts from least-significant bit in the left-most #uint8 in the array,
 * indexed by zero.
 *
 * Note: this function will not check whether the provided index is in bounds
 * 	for the provided #uint8 array.
 */
LOCAL_INLINE
uint8 rba_BCL_Core_Au8Lib_ExtractBit( const uint8 Src[], const size_t bitNo );


/*!
 * \brief Count number of bits from left-most "one" in #uint8 array.
 * 	\param[in] BufLen	Number of #uint8 in \a Src.
 * 	\param[in] Src		Array to use.
 * 	\return				Number of bits that follow left-most "one", as #size_t.
 *
 * Return the number of bits following the left-most "one", including this bit.
 * I.e., return the size (in bits) when interpreting the array at \a Src
 * as a most-significant bit first integer.
 */
LOCAL_INLINE
size_t rba_BCL_Core_Au8Lib_GetLenBits( const size_t BufLen, const uint8 Src[] );


/*!
 * \brief Check whether #uint8 array is #uint32-aligned
 * 	\param[in] BufLen	Number of #uint8 in \a Src.
 * 	\param[in] Src		Array to check.
 * 	\return #TRUE		\a Src is properly aligned as #uint32 array.
 * 	\return #FALSE		\a Src is not properly aligned.
 *
 * Check whether the given array at \a Src can be casted safely
 * to an #uint32 array.
 * Note that this function does NOT check whether the given
 * length is a multiple of four, that is, that the full length
 * of \a Src can be accessed by #uint32 memory operations.
 */
LOCAL_INLINE
boolean rba_BCL_Core_Au8Lib_IsAu32Aligned( const size_t BufLen, const uint8 Src[] );


/*!
 * \brief Check whether #uint8 array is a #uint32 array
 * 	\param[in] BufLen	Number of #uint8 in \a Src.
 * 	\param[in] Src		Array to check.
 * 	\return #TRUE		\a Src is an #uint32 array.
 * 	\return #FALSE		\a Src is not an #uint32 array.
 *
 * Check whether the given array at \a Src can be casted safely
 * to an #uint32 array and whether the given length is a multiple
 * of four. That is, check whether \a Src can be accessed by
 * #uint32 memory operations.
 */
LOCAL_INLINE
boolean rba_BCL_Core_Au8Lib_IsAu32( const size_t BufLen, const uint8 Src[] );


/*!
 * \brief Convert host-byte-order #uint32 array to big endian #uint8 array.
 *	\param[in] BufLen	Number of bytes in \a Dst.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *
 * Convert the #uint32 array \a Src, given in host byte order
 * to big endian. Word order will remain unchanged and the result
 * will be stored in \a Dst. \a BufLen shall be the size of the
 * destination buffer \a Dst, and \a Src shall have size \a BufLen
 * rounded UP to the next multiple of four.
 *
 * \a Dst and \a Src may be aliased.
 */
LOCAL_INLINE
void rba_BCL_Core_Au8Lib_Au32H2B( const size_t BufLen, uint8 Dst[], const uint32 Src[] );

/*!
 * \brief Convert host-byte-order #uint32 array to little endian #uint8 array.
 *	\param[in] BufLen	Number of bytes in \a Dst.
 *	\param[out] Dst		Buffer for result.
 *	\param[in] Src		Source buffer.
 *
 * Convert the #uint32 array \a Src, given in host byte order
 * to little endian. Word order will remain unchanged and the result
 * will be stored in \a Dst.  \a BufLen shall be the size of the
 * destination buffer \a Dst, and \a Src shall have size \a BufLen
 * rounded UP to the next multiple of four.
 *
 * \a Dst and \a Src may be aliased.
 */
LOCAL_INLINE
void rba_BCL_Core_Au8Lib_Au32H2L( const size_t BufLen, uint8 Dst[], const uint32 Src[] );


/************************************************************
 * Inline functions
 */

#include "rba_BCL_Core_au8lib_inl.h"


#endif /* RBA_BCL_CORE_AU8LIB_H */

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
 * AR40.3.0.0; 0     20.06.2013 SW84FE
 *   adapted file generated with new rba_BCL generator version
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   first source code versionof rba_BCL
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/