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
 * $Name______:rba_BCL_Core_bitops_c_inl$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: bitops_c_inl.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Bit manipulation and rotation functions: C version.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@de.bosch.com>
 *
 * This header file contains bit manipulation and
 * rotation functions in C that are independent of the
 * target architecture.
 *
 * Do not include this file directly, use core/common.h instead.
 */
#ifndef	RBA_BCL_CORE_BITOPS_C_INL_H
#define	RBA_BCL_CORE_BITOPS_C_INL_H


/*****************************************************************
 * bit-oriented functions
 */

LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Extr(
		const uint32 x,
		const unsigned offset,
		const unsigned length )
{
	unsigned high = (32U - length);

	return (uint32)((uint32)(x << (high-offset)) >> high);
}

LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_ExtrNI(
		const uint32 x,
		const unsigned offset,
		const unsigned length )
{
	return rba_BCL_Core_BitOps_Extr( x, offset, length );
}

LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Ins(
		const uint32 target,
		const uint32 src,
		const unsigned offset,
		const unsigned length )
{
	uint32 mask = (uint32)0xFFFFFFFFU;


	mask = (uint32)((mask >> (32 - length)) << offset);
	return (target & ~mask) | ((uint32)(src << offset) & mask);
}

LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_InsNI(
		const uint32 target,
		const uint32 src,
		const unsigned offset,
		const unsigned length )
{
	return rba_BCL_Core_BitOps_Ins( target, src, offset, length );
}

LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Shl( const uint32 x, const unsigned i )
{
	return (uint32)(x << i);
}


LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Shr( const uint32 x, const unsigned i)
{
	return (uint32)(x >> i);
}


LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Rol( const uint32 x, const unsigned i)
{
	return rba_BCL_Core_BitOps_Shl(x,i) | rba_BCL_Core_BitOps_Shr(x, 32U - i);
}


LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Ror( const uint32 x, const unsigned i)
{
	return rba_BCL_Core_BitOps_Shr(x,i) | rba_BCL_Core_BitOps_Shl(x, 32U - i);
}




/*****************************************************************
 * byte-oriented functions (mainly shortcuts)
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_ExtrByte(
		const uint32 x,
		const unsigned offset8 )
{
	return rba_BCL_Core_BitOps_Extr( x, offset8*8U, 8U );
}

LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_ExtrByteNI(
		const uint32 x,
		const unsigned offset8 )
{
	return rba_BCL_Core_BitOps_ExtrNI( x, offset8 << 3U, 8U );
}

LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_InsByte(
		const uint32 target,
		const uint32 src,
		const unsigned offset8 )
{
	return rba_BCL_Core_BitOps_Ins( target, src, offset8*8U, 8U );
}

LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_InsByteNI(
		const uint32 target,
		const uint32 src,
		const unsigned offset8 )
{
	return rba_BCL_Core_BitOps_InsNI( target, src, offset8 << 3U, 8U );
}

LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Shl8(
		const uint32 x,
		const unsigned i8 )
{
	return rba_BCL_Core_BitOps_Shl( x, i8 * 8U );
}


LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Shr8(
		const uint32 x,
		const unsigned i8 )
{
	return rba_BCL_Core_BitOps_Shr( x, i8 * 8U );
}


LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Rol8(
		const uint32 x,
		const unsigned i8 )
{
	return rba_BCL_Core_BitOps_Rol( x, i8 * 8U );
}


LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_Ror8(
		const uint32 x,
		const unsigned i8 )
{
	return rba_BCL_Core_BitOps_Ror( x, i8 * 8U );
}


/*
 * Very simple version using only shifts.
 *
 * This code is non-optimal if there are dedicated
 * ROL instructions for 32bit words, or, even better
 * dedicated instructions to get the job done.
 *
 * Target complexity: 9 instructions, 2 temporary registers.
 */
LOCAL_INLINE
uint32 rba_BCL_Core_BitOps_SwapBytes(
		const uint32 x )
{
	return (
			( x << 24U)
			| ((x <<  8U) & (uint32)0x00ff0000U)
			| ((x >>  8U) & (uint32)0x0000ff00U)
			| (x >> 24U)
		);
}


#endif /* RBA_BCL_CORE_BITOPS_C_INL_H */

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