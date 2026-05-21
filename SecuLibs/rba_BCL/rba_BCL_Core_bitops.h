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
 * $Name______:rba_BCL_Core_bitops$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: bitops.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Bit manipulation and rotation functions.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@de.bosch.com>
 *
 * This header file contains the declaration of bit
 * manipulation and rotation functions.
 *
 * Furthermore, it will include the core/bitops_inl.h
 * which contains the actual implementation (architecture
 * may override these functions).
 * If compiler optimisations are turned off, the C version
 * from core/bitops_c_inl.h will be used instead, as inline
 * assembly may not work properly in this case.
 *
 * Generally speaking, all functions accept offsets and
 * lengths as immediate values, as makes a difference
 * in inline assembly. Functions that accept such values
 * also in registers have the suffix NI.
 *
 * Do not include this file directly, use core/common.h
 * instead.
 */
#ifndef	RBA_BCL_CORE_BITOPS_H
#define	RBA_BCL_CORE_BITOPS_H




/*****************************************************************
 * bit-oriented functions
 */


/*!
 * \brief Extract a number of bits from #uint32 value.
 *	\param[in] x		Word to use as source.
 *	\param[in] offset	Start offset in bits.
 *	\param[in] length	Length in bits.
 *	\return			The extracted bits.
 *
 * Extract \a length bits from \a x, starting at offset \a offset
 * bits, where the least significant bit is numbered 0.
 * \a offset and \a length have to be immediate values.
 *
 * Some architectures may have a special instruction for this.
 *
 * \note For invalid combinations of \a offset and \a length,
 *		the result is undefined.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Extr(
		const uint32 x,
		const unsigned offset,
		const unsigned length );


/*!
 * \brief Extract a number of bits from #uint32 value.
 *	\param[in] x		Word to use as source.
 *	\param[in] offset	Start offset in bits.
 *	\param[in] length	Length in bits.
 *	\return			The extracted bits.
 *
 * Extract \a length bits from \a x, starting at offset \a offset
 * bits, where the least significant bit is numbered 0.
 * \a length has to be an immediate value, \a offset is allowed
 * to be a register.
 *
 * Some architectures may have a special instruction for this.
 *
 * \note For invalid combinations of \a offset and \a length,
 *		the result is undefined.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_ExtrNI(
		const uint32 x,
		const unsigned offset,
		const unsigned length );


/*!
 * \brief Insert a number of bits into #uint32 value.
 *	\param[in] target	Word in which \a src will be inserted.
 *	\param[in] src		Word to be inserted.
 *	\param[in] offset	Start offset in bits.
 *	\param[in] length	Number of bits to insert.
 *	\return			\a target combined with \a src.
 *
 * Extract \a length bits from src, starting at offset 0 and
 * insert it at offset \a offset into \a target.
 * \a offset and \a length have to be immediate values.
 *
 * For example, inserting 4 bits of 0x10FEDCBAU into 0x23456789U
 * at offset 8 will result in 0x23456A89U.
 *
 * \note For invalid combinations of \a offset and \a length,
 *		the result is undefined.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Ins(
		const uint32 target,
		const uint32 src,
		const unsigned offset,
		const unsigned length );


/*!
 * \brief Insert a number of bits into #uint32 value.
 *	\param[in] target	Word in which \a src will be inserted.
 *	\param[in] src		Word to be inserted.
 *	\param[in] offset	Start offset in bits.
 *	\param[in] length	Number of bits to insert.
 *	\return			\a target combined with \a src.
 *
 * Extract \a length bits from src, starting at offset 0 and
 * insert it at offset \a offset into \a target.
 * \a length has to be an immediate value, \a offset is allowed
 * to be a register.
 *
 * For example, inserting 4 bits of 0x10FEDCBAU into 0x23456789U
 * at offset 8 will result in 0x23456A89U.
 *
 * \note For invalid combinations of \a offset and \a length,
 *		the result is undefined.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_InsNI(
		const uint32 target,
		const uint32 src,
		const unsigned offset,
		const unsigned length );


/*!
 * \brief Shift #uint32 value to the left.
 *	\param[in] x	Value to shift.
 *	\param[in] i	Number of bits to shift.
 *	\return		\a x shifted \a i bits to the left.
 *
 * Shift #uint32 value \a x by \a i bits to the
 * left.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Shl( const uint32 x, const unsigned i );


/*!
 * \brief Shift #uint32 value to the right.
 *	\param[in] x	Value to shift.
 *	\param[in] i	Number of bits to shift.
 *	\return		\a x shifted \a i bits to the right.
 *
 * Shift uint32 value \a x by \a i bits to the
 * right.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Shr( const uint32 x, const unsigned i);



/*!
 * \brief Rotate #uint32 value to the left.
 *	\param[in] x	Value to rotate.
 *	\param[in] i	Number of bits to rotate.
 *	\return		\a x rotated \a i bits to the left.
 *
 * Rotate #uint32 value \a x by \a i bits to the
 * left.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Rol( const uint32 x, const unsigned i);


/*!
 * \brief Rotate #uint32 value to the right.
 *	\param[in] x	Value to rotate.
 *	\param[in] i	Number of bits to rotate.
 *	\return		\a x rotated \a i bits to the right.
 *
 * Rotate #uint32 value \a x by \a i bits to the
 * right.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Ror( const uint32 x, const unsigned i);




/*****************************************************************
 * byte-oriented functions (mainly shortcuts)
 */
/*!
 * \brief Extract one byte from #uint32 value.
 *	\param[in] x		Word to use as source.
 *	\param[in] offset8	Start offset in bytes.
 *	\return			The extracted byte.
 *
 * Extract 8 bits from \a x, starting at offset \a offset8 * 8
 * bits.
 * \a offset8 has to be an immediate value.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_ExtrByte(
		const uint32 x,
		const unsigned offset8 );


/*!
 * \brief Extract one byte from #uint32 value.
 *	\param[in] x		Word to use as source.
 *	\param[in] offset8	Start offset in bytes.
 *	\return			The extracted byte.
 *
 * Extract 8 bits from \a x, starting at offset \a offset8 * 8
 * bits. If you already know the offset in bits, use
 * rba_BCL_Core_BitOps_ExtrNI() directly.
 * \a offset8 may be a register.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_ExtrByteNI(
		const uint32 x,
		const unsigned offset8 );

/*!
 * \brief Insert one byte into #uint32 value.
 *	\param[in] target	Word in which \a src will be inserted.
 *	\param[in] src		Byte to be inserted.
 *	\param[in] offset8	Start offset in bytes.
 *	\return			\a target combined with \a src.
 *
 * Insert 8 bits from \a src into \a target at offset \a offset8 * 8
 * bits.
 * \a offset8 has to be an immediate value.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_InsByte(
		const uint32 target,
		const uint32 src,
		const unsigned offset8 );

/*!
 * \brief Insert one byte into #uint32 value.
 *	\param[in] target	Word in which \a src will be inserted.
 *	\param[in] src		Byte to be inserted.
 *	\param[in] offset8	Start offset in bytes.
 *	\return			\a target combined with \a src.
 *
 * Insert 8 bits from \a src into \a target at offset \a offset8 * 8
 * bits. If you already know the offset in bits, use
 * rba_BCL_Core_BitOps_InsNI() directly.
 * \a offset8 may be a register.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_InsByteNI(
		const uint32 target,
		const uint32 src,
		const unsigned offset8 );


/*!
 * \brief Shift #uint32 value to the left (byte-wise).
 *	\param[in] x	Value to shift.
 *	\param[in] i8	Number of bytes to shift.
 *	\return		Shifted \a x.
 *
 * Shift \a x by i8 * 8 bits to the left.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Shl8(
		const uint32 x,
		const unsigned i8 );


/*!
 * \brief Shift #uint32 value to the right (byte-wise).
 *	\param[in] x	Value to shift.
 *	\param[in] i8	Number of bytes to shift.
 *	\return		Shifted \a x.
 *
 * Shift \a x by i8 * 8 bits to the right.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Shr8(
		const uint32 x,
		const unsigned i8 );


/*!
 * \brief Rotate #uint32 value to the left (byte-wise).
 *	\param[in] x	Value to rotate.
 *	\param[in] i8	Number of bytes to rotate.
 *	\return		Rotated \a x.
 *
 * Rotate \a x by i8 * 8 bits to the left.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Rol8(
		const uint32 x,
		const unsigned i8 );


/*!
 * \brief Rotate #uint32 value to the right (byte-wise).
 *	\param[in] x	Value to rotate.
 *	\param[in] i8	Number of bytes to rotate.
 *	\return		Rotated \a x.
 *
 * Rotate \a x by i8 * 8 bits to the right.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Ror8(
		const uint32 x,
		const unsigned i8 );


/*!
 * \brief Swap bytes in #uint32 value.
 * 	\param[in] x	Value to swap.
 * 	\return			Swapped \a x.
 *
 * Swap bytes in \a x, i.e., byte 0->3, 1->2, 2->1, 3->0.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_SwapBytes(
		const uint32 x );




/*
 * Include inline functions.
 * 	If compiler optimisations are off, always use
 *  C version as inline assembly may not work in
 *  this case.
 */
#if ((rba_BCL_CONFIG_CC_OPTIMIZE_OFF == 1) || (rba_BCL_CONFIG_ARCH_WITH_ASM != 1))
#  include "rba_BCL_Core_bitops_c_inl.h"
#else
#  include "rba_BCL_Core_bitops_inl.h"
#endif


#endif /* RBA_BCL_CORE_BITOPS_H */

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