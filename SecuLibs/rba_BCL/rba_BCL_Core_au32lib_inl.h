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
 * $Name______:rba_BCL_Core_au32lib_inl$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: au32lib_inl.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Unsigned 32 Bit Integer Manipulation Library: default inlines.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *		   <robert.szerwinski@de.bosch.com>
 *
 * This header file contains functions to manipulate arrays
 * of uint32 arrays. This can be seen as a kind of very
 * simple multi-precision arithmetic.
 *
 * Where necessary, it is assumed that native byte order
 * is used in all #uint32 words, and that word order is
 * most-significant word first.
 *
 * This default implementation may be overridden by
 * optimised versions on a given platform.
 */
#ifndef	RBA_BCL_CORE_AU32LIB_INL_H
#define	RBA_BCL_CORE_AU32LIB_INL_H

/************************************************************
 * Type definitions
 */

/************************************************************
 * C preprocessor definitions
 */

/************************************************************
 * Public declarations
 */

/************************************************************
 * Inline functions
 */

LOCAL_INLINE
void rba_BCL_Core_Au32Lib_SetI( const size_t Num, uint32 Dst[], const uint32 Word )
{
	size_t i;

	for( i=0; i < Num; i++ )
	{
		Dst[i] = Word;
	}
}

LOCAL_INLINE
void rba_BCL_Core_Au32Lib_Wipe( const size_t Num, uint32 Dst[] )
{
	size_t i;

	for( i=0; i < Num; i++ )
	{
		Dst[i] = (uint32)0xdeadbeefU;
	}
}


LOCAL_INLINE
void rba_BCL_Core_Au32Lib_Set( const size_t Num, uint32 Dst[], const uint32 Src[] )
{
	size_t i;
	
	for( i=0; i < Num; i++ )
	{
		Dst[i] = Src[i];
	}
}


LOCAL_INLINE
boolean rba_BCL_Core_Au32Lib_Eq( const size_t Num, const uint32 Src1[], const uint32 Src2[] )
{
	size_t i;
	uint32 diff;

	diff = (uint32)0;
	for( i=0; i < Num; i++ )
	{
		diff |= Src1[i] ^ Src2[i];
	}

	/* Explicit cast to boolean for compilers that assume boolean is int */
	return (boolean)(diff == (uint32)0);
}


LOCAL_INLINE
void rba_BCL_Core_Au32Lib_Xor( const size_t Num, uint32 Dst[], const uint32 Src1[], const uint32 Src2[] )
{
	size_t i;
	
	for( i=0; i < Num; i++ )
	{
		Dst[i] = Src1[i] ^ Src2[i];
	}
}

LOCAL_INLINE
void rba_BCL_Core_Au32Lib_XorI( const size_t Num, uint32 Dst[], const uint32 Src1[], const uint32 Src2 )
{
	size_t i;

	for( i=0; i < Num; i++ )
	{
		Dst[i] = Src1[i] ^ Src2;
	}
}


LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_Add( const size_t Num, uint32 Dst[], const uint32 Src1[], const uint32 Src2[] )
{
	size_t i;
	uint32 carry;
	
	carry = (uint32)0;
	for( i=Num; i > 0; i-- )
	{
		Dst[i-1] = Src1[i-1] + Src2[i-1] + carry;
		carry = (Dst[i-1] > Src2[i-1])? (uint32)0 : ((Dst[i-1] < Src2[i-1])? (uint32)1 : carry);
	}
	
	return carry;
}


LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_AddI( const size_t Num, uint32 Dst[], const uint32 Src1[], const uint32 Src2 )
{
	size_t i;
	uint32 carry, src;
	
	Dst[Num-1] = Src1[Num-1] + Src2;
	carry = (Dst[Num-1] < Src2)? (uint32)1 : (uint32)0;
	for( i=Num-1; i > 0; i-- )
	{
		src = Src1[i-1];
		Dst[i-1] = src + carry;
		carry = (Dst[i-1] < src)? (uint32)1 : (uint32)0;
	}
	
	return carry;	
}


LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_AddBE(
		const size_t opWords_l,
		uint32 dstBE_pau32[],
		const uint32 src1BE_pau32[],
		const uint32 src2BE_pau32[] )
{
	uint32 carry_u32, dst_u32, src1_u32, src2_u32;	/* host byte order */
	size_t i;


	carry_u32 = (uint32)0;
	for( i=opWords_l; i > 0; i-- )
	{
		src1_u32 = rba_BCL_Core_ENDIAN_B2H_U32(src1BE_pau32[i-1]);
		src2_u32 = rba_BCL_Core_ENDIAN_B2H_U32(src2BE_pau32[i-1]);
		dst_u32	 = src1_u32 + src2_u32 + carry_u32;
		dstBE_pau32[i-1] = rba_BCL_Core_ENDIAN_H2B_U32(dst_u32);
		carry_u32 = (dst_u32 > src2_u32)? (uint32)0 : ((dst_u32 < src2_u32)? (uint32)1 : carry_u32);
	}

	return carry_u32;
}


LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_AddBEI(
		const size_t opWords_l,
		uint32 dstBE_pau32[],
		const uint32 src1BE_pau32[],
		const uint32 src2_u32 )
{
	uint32 carry_u32, src1_u32, dst_u32;	/* host byte order */
	size_t i;


	src1_u32 = rba_BCL_Core_ENDIAN_B2H_U32(src1BE_pau32[opWords_l-1]);
	dst_u32	 = src1_u32 + src2_u32;
	carry_u32 = (dst_u32 < src2_u32)? (uint32)1 : (uint32)0;
	dstBE_pau32[opWords_l-1] = rba_BCL_Core_ENDIAN_H2B_U32(dst_u32);
	for( i=opWords_l-1; i > 0; i-- )
	{
		src1_u32 = rba_BCL_Core_ENDIAN_B2H_U32(src1BE_pau32[i-1]);
		dst_u32 = src1_u32 + carry_u32;
		dstBE_pau32[i-1] = rba_BCL_Core_ENDIAN_H2B_U32(dst_u32);
		carry_u32 = (dst_u32 < src1_u32)? (uint32)1 : (uint32)0;
	}

	return carry_u32;
}


LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_SubBEI(
		const size_t opWords_l,
		uint32 dstBE_pau32[],
		const uint32 src1BE_pau32[],
		const uint32 src2_u32 )
{
	uint32 borrow_u32, src1_u32, dst_u32;	/* host byte order */
	size_t i;


	src1_u32 = rba_BCL_Core_ENDIAN_B2H_U32(src1BE_pau32[opWords_l-1]);
	dst_u32	 = src1_u32 - src2_u32;
	borrow_u32 = (dst_u32 > src1_u32)? (uint32)1 : (uint32)0;
	dstBE_pau32[opWords_l-1] = rba_BCL_Core_ENDIAN_H2B_U32(dst_u32);
	for( i=opWords_l-1; i > 0; i-- )
	{
		src1_u32 = rba_BCL_Core_ENDIAN_B2H_U32(src1BE_pau32[i-1]);
		dst_u32 = src1_u32 - borrow_u32;
		dstBE_pau32[i-1] = rba_BCL_Core_ENDIAN_H2B_U32(dst_u32);
		borrow_u32 = (dst_u32 > src1_u32)? (uint32)1 : (uint32)0;
	}

	return borrow_u32;
}


LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_AddL( const size_t Num, uint32 Dst[], const uint32 Src1[], const size_t Src2 )
{
	uint32 carry;


	carry = rba_BCL_Core_Au32Lib_AddI( Num, Dst, Src1, (uint32)Src2 );
#if (rba_BCL_CONFIG_ARCH_SIZET_64 == 1)
	if( Num > 1 )
	{
		carry += rba_BCL_Core_Au32Lib_AddI( Num-1, Dst, Src1, (uint32)(Src2 >> 32));
	}
#endif /* (rba_BCL_CONFIG_ARCH_SIZET_64 == 1) */

	return carry;
}

LOCAL_INLINE
void rba_BCL_Core_Au32Lib_Mod2E( const size_t Num, uint32 Dst[], const uint32 Src[], const size_t Exp )
{
	size_t numCopy;
	uint32 mask;

	numCopy = Exp / 32;
	rba_BCL_Core_Au32Lib_SetI( Num-numCopy-1, &Dst[0], (uint32)0 );
	rba_BCL_Core_Au32Lib_Set( numCopy, &Dst[Num-numCopy], &Src[Num-numCopy] );
	mask = 0xFFFFFFFFU >> (32-(Exp % 32));
	Dst[Num-numCopy-1] = Src[Num-numCopy-1] & mask;
}


LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_Shl1( const size_t Num, uint32 Dst[], const uint32 Src[] )
{
	size_t i;
	uint32 tmp, carry;

	carry = (uint32)0;
	for( i = Num; i > 0; i-- )
	{
		tmp = Src[i-1];
		Dst[i-1] = (uint32)(tmp << 1) | carry;
		carry = (uint32)(tmp >> 31);
	}

	return carry;
}


LOCAL_INLINE
uint32 rba_BCL_Core_Au32Lib_Shr1( const size_t Num, uint32 Dst[], const uint32 Src[] )
{
	size_t i;
	uint32 tmp, carry;

	carry = (uint32)0;	
	for( i = 0; i < Num; i++ )
	{
		tmp = Src[i];
		Dst[i] = (uint32)(tmp >> 1) | carry;
		carry = (uint32)(tmp << 31);
	}

	return (uint32)(carry >> 31);
}


LOCAL_INLINE
void rba_BCL_Core_Au32Lib_SwapB( const size_t Num, uint32 Dst[], const uint32 Src[] )
{
	size_t i;
	uint32 in, out;

	for( i = 0; i < Num; i++ )
	{
		in = Src[i];
		out = rba_BCL_Core_BitOps_SwapBytes( in );
		Dst[i] = out;
	}
}


LOCAL_INLINE
void rba_BCL_Core_Au32Lib_B2H( const size_t Num, uint32 Dst[], const uint32 Src[] )
{
#if (rba_BCL_CONFIG_ARCH_ENDIAN_BIG == 1)
	rba_BCL_Core_Au32Lib_Set( Num, &Dst[0], &Src[0] );
#else
	rba_BCL_Core_Au32Lib_SwapB( Num, &Dst[0], &Src[0] );
#endif
}


LOCAL_INLINE
void rba_BCL_Core_Au32Lib_H2B( const size_t Num, uint32 Dst[], const uint32 Src[] )
{
#if (rba_BCL_CONFIG_ARCH_ENDIAN_BIG == 1)
	rba_BCL_Core_Au32Lib_Set( Num, &Dst[0], &Src[0] );
#else
	rba_BCL_Core_Au32Lib_SwapB( Num, &Dst[0], &Src[0] );
#endif
}

LOCAL_INLINE
void rba_BCL_Core_Au32Lib_L2H( const size_t Num, uint32 Dst[], const uint32 Src[] )
{
#if (rba_BCL_CONFIG_ARCH_ENDIAN_BIG == 1)
	rba_BCL_Core_Au32Lib_SwapB( Num, &Dst[0], &Src[0] );
#else
	rba_BCL_Core_Au32Lib_Set( Num, &Dst[0], &Src[0] );
#endif
}


LOCAL_INLINE
void rba_BCL_Core_Au32Lib_H2L( const size_t Num, uint32 Dst[], const uint32 Src[] )
{
#if (rba_BCL_CONFIG_ARCH_ENDIAN_BIG == 1)
	rba_BCL_Core_Au32Lib_SwapB( Num, &Dst[0], &Src[0] );
#else
	rba_BCL_Core_Au32Lib_Set( Num, &Dst[0], &Src[0] );
#endif
}


#endif /* RBA_BCL_CORE_AU32LIB_INL_H */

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