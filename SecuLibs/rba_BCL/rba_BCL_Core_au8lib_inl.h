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
 * $Name______:rba_BCL_Core_au8lib_inl$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: au8lib_inl.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Unsigned 8 Bit Integer Manipulation Library.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *		   <robert.szerwinski@de.bosch.com>
 *
 * This header file contains the declaration of functions
 * to manipulate arrays of uint8. This can be seen as a
 * kind of very simple multi-precision arithmetic.
 *
 * Where necessary, it is assumed that byte order is
 * most-significant byte first.
 */
#ifndef	RBA_BCL_CORE_AU8LIB_INL_H
#define	RBA_BCL_CORE_AU8LIB_INL_H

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
uint8 rba_BCL_Core_Au8Lib_Shl1( const size_t BufLen, uint8 Dst[], const uint8 Src[] )
{
	size_t i;
	uint8 tmp, carry;

	carry = (uint8)0x00;
	for( i = BufLen; i > 0U; i-- )
	{
		tmp = Src[i-1U];
		Dst[i-1U] = (uint8)(tmp << 1U) | carry;
		carry = (uint8)(tmp >> 7U);
	}

	return carry;
}


LOCAL_INLINE
uint8 rba_BCL_Core_Au8Lib_Shr1( const size_t BufLen, uint8 Dst[], const uint8 Src[] )
{
	size_t i;
	uint8 tmp, carry;

	carry = (uint8)0x00;
	for( i=0U; i < BufLen; i++ )
	{
		tmp = Src[i];
		Dst[i] = (uint8)(tmp >> 1U) | carry;
		carry = (uint8)(tmp << 7U);
	}

	return (uint8)(carry >> 7U);
}

LOCAL_INLINE
void rba_BCL_Core_Au8Lib_SetI( const size_t BufLen, uint8 Dst[], const uint8 value )
{
	size_t i;

	for( i=0U; i < BufLen; i++ )
	{
		Dst[i] = value;
	}
}


LOCAL_INLINE
void rba_BCL_Core_Au8Lib_Set( const size_t BufLen, uint8 Dst[], const uint8 Src[] )
{
	size_t i;

	for( i=0U; i < BufLen; i++ )
	{
		Dst[i] = Src[i];
	}
}

LOCAL_INLINE
void rba_BCL_Core_Au8Lib_Xor(
		const size_t BufLen,
		uint8 Dst[],
		const uint8 Src1[],
		const uint8 Src2[] )
{
	size_t i;

	for( i=0U; i < BufLen; i++ )
	{
		Dst[i] = Src1[i] ^ Src2[i];
	}
}


LOCAL_INLINE
int rba_BCL_Core_Au8Lib_Cmp( const size_t BufLen, const uint8 Src1[], const uint8 Src2[] )
{
	int result = (int)FALSE;	/* equal and FALSE */
	int lt, ht;		/* boolean */
	size_t i;

	/* compare w/ constant run-time */
	for( i=0U; i < BufLen; i++ )
	{
		lt = (int)(Src1[i] < Src2[i]);
		ht = (int)(Src1[i] > Src2[i]);
		result = (( (int)(!((boolean)result)) * (ht-lt)) + result);
	}

	return result;
}


LOCAL_INLINE
int rba_BCL_Core_Au8Lib_CmpI( const size_t BufLen, const uint8 Src1[], const uint8 Src2 )
{
	int result = (int)FALSE;
	int lt, ht;
	size_t i;


	for( i=0U; i < (BufLen-1U); i++)
	{
		result |= (int)(Src1[i] > 0U);
	}
	lt = (int)(Src1[BufLen-1] < Src2);
	ht = (int)(Src1[BufLen-1] > Src2);
	result = (( (int)(!(boolean)(result)) * (ht-lt)) + result);

	return result;
}


LOCAL_INLINE
uint8 rba_BCL_Core_Au8Lib_ExtractBit( const uint8 Src[], const size_t bitNo )
{
	return ((Src[bitNo >> 3U] >> (7U-(bitNo & 7U))) & 1U);
}


LOCAL_INLINE
size_t rba_BCL_Core_Au8Lib_GetLenBits( const size_t BufLen, const uint8 Src[] )
{
	size_t i, numBits_l;
	uint8 mask_u8;


	numBits_l = BufLen * 8U;
	if( BufLen > 0U )
	{
		/* find first uint8 that is != 0, except last one */
		for( i = 0U; ((i < (BufLen-1U)) && (Src[i] == 0U)); i++ )
		{
			numBits_l -= 8U;
		}

		/* add number of leading zero bits */
		for( mask_u8 = (uint8)0xFF; (Src[i] & mask_u8) != 0U; mask_u8 <<= 1U)
		{
			numBits_l++;
		}
		numBits_l -= 8U;
	}


	return numBits_l;
}


LOCAL_INLINE
boolean rba_BCL_Core_Au8Lib_IsAu32Aligned( /*@unused@*/ const size_t BufLen, const uint8 Src[] )
{
	rba_BCL_Core_PARAM_UNUSED(BufLen);

	/* Explicit cast to boolean for compilers that assume boolean is int */
	/* MISRA RULE 11.3 VIOLATION: cast necessary to compute bitwise-and */
	return (boolean)(((size_t)Src & (size_t)3) == (size_t)0);
}


LOCAL_INLINE
boolean rba_BCL_Core_Au8Lib_IsAu32( const size_t BufLen, const uint8 Src[] )
{
	/* Explicit cast to boolean for compilers that assume boolean is int */
	/* MISRA RULE 11.3 VIOLATION: cast necessary to compute bitwise-and */
	return (boolean)(
			(((size_t)Src & (size_t)3) == (size_t)0)
			&& ((BufLen & (size_t)3) == (size_t)0)
		);
}


LOCAL_INLINE
void rba_BCL_Core_Au8Lib_Au32H2B( const size_t BufLen, uint8 Dst[], const uint32 Src[] )
{
	size_t offset32, offset8, i;


	offset8 = (size_t)0;
	for( offset32 = 0U; offset32 < (BufLen >> 2U); offset32++ )
	{
		rba_BCL_Core_ENDIAN_H2B_U32_AU8( Src[offset32], &Dst[offset8]);
		offset8 += (size_t)4U;
	}
	for( i = 0U; i < (BufLen & (size_t)3U); i++ )
	{
		Dst[offset8 + i] = (uint8)rba_BCL_Core_BitOps_ExtrByteNI(
				Src[offset32],
				(unsigned)(3U - i));
	}
}


LOCAL_INLINE
void rba_BCL_Core_Au8Lib_Au32H2L( const size_t BufLen, uint8 Dst[], const uint32 Src[] )
{
	size_t offset32, offset8, i;


	offset8 = (size_t)0U;
	for( offset32 = 0U; offset32 < (BufLen >> 2U); offset32++ )
	{
		rba_BCL_Core_ENDIAN_H2L_U32_AU8( Src[offset32], &Dst[offset8]);
		offset8 += (size_t)4U;
	}
	for( i = 0U; i < (BufLen & (size_t)3); i++ )
	{
		Dst[offset8 + i] = (uint8)rba_BCL_Core_BitOps_ExtrByteNI(
				Src[offset32],
				(unsigned)i);
	}
}


#endif /* RBA_BCL_CORE_AU8LIB_INL_H */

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