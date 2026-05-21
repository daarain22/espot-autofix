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
 * $Name______:rba_BCL_Core_endian$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*****************************************************************
 * $Id: endian.h 104 2014-10-16 15:46:10Z fgrehl $
 */
/*!
 * \file
 * \brief Endianess handling functions.
 *
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *		   <robert.szerwinski@de.bosch.com>
 *
 * This header file contains macros to convert between
 * host and network byte order.
 *
 * To optimise performance on a given platform, create
 * a header file in arch/$(ARCH)/include/core. It will
 * override the contents of this file.
 *
 * Do not include this file directly, use core/common.h
 * instead.
 */
#ifndef	RBA_BCL_CORE_ENDIAN_H
#define	RBA_BCL_CORE_ENDIAN_H


/*!
 * \brief Write #uint32 to #uint8[4] array in big endian byte order.
 *	\param[in] src		Input value of type #uint32.
 *	\param[out] pDst	Destination array of type #uint8[4].
 *
 * This macro will write the #uint32 value \a src to the
 * arbitrarily-aligned #uint8[4] array \a pDst, storing the
 * bytes in big endian byte order.
 *
 * C-prototype:
 * \code
 *	  void rba_BCL_Core_ENDIAN_H2B_U32_AU8( const uint32 src, uint8 pDst[4] );
 * \endcode
 */
#define rba_BCL_Core_ENDIAN_H2B_U32_AU8(src, pDst)						\
	do {														\
		(pDst)[0] = (uint8)rba_BCL_Core_BitOps_ExtrByte( (src), 3U);	\
		(pDst)[1] = (uint8)rba_BCL_Core_BitOps_ExtrByte( (src), 2U);	\
		(pDst)[2] = (uint8)rba_BCL_Core_BitOps_ExtrByte( (src), 1U);	\
		(pDst)[3] = (uint8)rba_BCL_Core_BitOps_ExtrByte( (src), 0U);	\
	} while (FALSE)



/*!
 * \brief Write #uint32 to #uint8[4] array in little endian byte order.
 *	\param[in] src		Input value of type #uint32.
 *	\param[out] pDst	Destination array of type #uint8[4].
 *
 * This macro will write the #uint32 value \a src to the
 * arbitrarily-aligned #uint8[4] array \a pDst, storing the
 * bytes in little endian byte order.
 *
 * C-prototype:
 * \code
 *	  void rba_BCL_Core_ENDIAN_H2L_U32_AU8( const uint32 src, uint8 pDst[4] );
 * \endcode
 */
#define rba_BCL_Core_ENDIAN_H2L_U32_AU8(src, pDst)						\
	do {														\
		(pDst)[0] = (uint8)rba_BCL_Core_BitOps_ExtrByte( (src), 0U);	\
		(pDst)[1] = (uint8)rba_BCL_Core_BitOps_ExtrByte( (src), 1U);	\
		(pDst)[2] = (uint8)rba_BCL_Core_BitOps_ExtrByte( (src), 2U);	\
		(pDst)[3] = (uint8)rba_BCL_Core_BitOps_ExtrByte( (src), 3U);	\
	} while (FALSE)





/*!
 * \brief Write #uint8[4] array to #uint32 in little endian byte order.
 *	\param[in] pSrc		Input array of type #uint8[4].
 *	\param[out] dst		Destination #uint32 symbol.
 *
 * This macro will write the arbitrarily-aligned #uint8[4]
 * array \a pSrc to the #uint32 value \a dst in little endian
 * byte order.
 */
#define rba_BCL_Core_ENDIAN_L2H_AU8_U32( pSrc, dst )					\
	do {								\
		(dst) = (uint32)((pSrc)[0]);				\
		(dst) = rba_BCL_Core_BitOps_InsByte( (dst), (uint32)((pSrc)[1]), 1U );	\
		(dst) = rba_BCL_Core_BitOps_InsByte( (dst), (uint32)((pSrc)[2]), 2U );	\
		(dst) = rba_BCL_Core_BitOps_InsByte( (dst), (uint32)((pSrc)[3]), 3U );	\
	} while (FALSE)



/*!
 * \brief Write #uint8[4] array to #uint32 in big endian byte order.
 *	\param[in] pSrc		Input array of type #uint8[4].
 *	\param[out] dst		Destination #uint32 symbol.
 *
 * This macro will write the arbitrarily-aligned #uint8[4]
 * array \a pSrc to the #uint32 value \a dst in big endian
 * byte order.
 */
#define rba_BCL_Core_ENDIAN_B2H_AU8_U32( pSrc, dst )					\
	do {								\
		(dst) = (uint32)((pSrc)[3]);				\
		(dst) = rba_BCL_Core_BitOps_InsByte( (dst), (uint32)((pSrc)[2]), 1U );	\
		(dst) = rba_BCL_Core_BitOps_InsByte( (dst), (uint32)((pSrc)[1]), 2U );	\
		(dst) = rba_BCL_Core_BitOps_InsByte( (dst), (uint32)((pSrc)[0]), 3U );	\
	} while (FALSE)


/*!
 * \brief Swap byte order in #uint32 value.
 *	\param[in] src	Input #uint32 value.
 *	\return		\a src in reversed byte order.
 *
 * This macro will reverse the byte order of the given
 * #uint32 value \a src and return it.
 *
 * This code is intended to be used by the C preprocessor,
 * as it is non-optimal if there are dedicated ROL
 * instructions for 32bit words, or even dedicated
 * instructions for this.
 */
#define rba_BCL_Core_ENDIAN_SWAPBYTES_U32( src )			\
	(												\
		  ((src) << 24U)							\
		| (((src) << 8U) & 0x00ff0000U)				\
		| (((src) >> 8U) & 0x0000ff00U)				\
		| ((src) >> 24U)							\
	)



/*!
 * \def rba_BCL_Core_ENDIAN_H2B_U32(x)
 * \brief Convert #uint32 value from host to big endian byte order.
 *	\param[in] x	Input value of type #uint32 in host byte order.
 *	\return		\a x in big endian byte order.
 */


/*!
 * \def rba_BCL_Core_ENDIAN_B2H_U32(x)
 * \brief Convert #uint32 value from big endian to host byte order.
 *	\param[in] x	Input value of type #uint32 in big endian byte order.
 *	\return		\a x in host byte order.
 */


/*!
 * \def rba_BCL_Core_ENDIAN_H2L_U32(x)
 * \brief Convert #uint32 value from host to little endian byte order.
 *	\param[in] x	Input value of type #uint32 in host byte order.
 *	\return		\a x in little endian byte order.
 */


/*!
 * \def rba_BCL_Core_ENDIAN_L2H_U32(x)
 * \brief Convert #uint32 value from little endian to host byte order.
 *	\param[in] x	Input value of type #uint32 in little endian byte order.
 *	\return		\a x in host byte order.
 */


/*!
 * \def rba_BCL_Core_ENDIAN_H2B_IU32(x)
 * \brief Convert #uint32 value from host to big endian byte order.
 *	\param[in] x	Input value of type #uint32 in host byte order.
 *	\return		\a x in big endian byte order.
 *
 * This version is guaranteed to work in the C preprocessor.
 */

/*!
 * \def rba_BCL_Core_ENDIAN_B2H_IU32(x)
 * \brief Convert #uint32 value from big endian to host byte order.
 *	\param[in] x	Input value of type #uint32 in big endian byte order.
 *	\return		\a x in host byte order.
 *
 * This version is guaranteed to work in the C preprocessor.
 */

/*!
 * \def rba_BCL_Core_ENDIAN_H2L_IU32(x)
 * \brief Convert #uint32 value from host to little endian byte order.
 *	\param[in] x	Input value of type #uint32 in host byte order.
 *	\return		\a x in little endian byte order.
 *
 * This version is guaranteed to work in the C preprocessor.
 */


/*!
 * \def rba_BCL_Core_ENDIAN_L2H_IU32(x)
 * \brief Convert #uint32 value from little endian to host byte order.
 *	\param[in] x	Input value of type #uint32 in little endian byte order.
 *	\return		\a x in host byte order.
 *
 * This version is guaranteed to work in the C preprocessor.
 */
/*
 * map endianess conversion functions to swap if necessary
 */
#if (rba_BCL_CONFIG_ARCH_ENDIAN_BIG == 1)
#  define rba_BCL_Core_ENDIAN_H2B_U32(x)			(x)
#  define rba_BCL_Core_ENDIAN_B2H_U32(x)			(x)
#  define rba_BCL_Core_ENDIAN_H2L_U32(x)			rba_BCL_Core_BitOps_SwapBytes(x)
#  define rba_BCL_Core_ENDIAN_L2H_U32(x)			rba_BCL_Core_BitOps_SwapBytes(x)
#  define rba_BCL_Core_ENDIAN_H2B_IU32(x)			(x)
#  define rba_BCL_Core_ENDIAN_B2H_IU32(x)			(x)
#  define rba_BCL_Core_ENDIAN_H2L_IU32(x)			rba_BCL_Core_ENDIAN_SWAPBYTES_U32(x)
#  define rba_BCL_Core_ENDIAN_L2H_IU32(x)			rba_BCL_Core_ENDIAN_SWAPBYTES_U32(x)

#elif (rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE == 1)
#  define rba_BCL_Core_ENDIAN_H2L_U32(x)			(x)
#  define rba_BCL_Core_ENDIAN_L2H_U32(x)			(x)
#  define rba_BCL_Core_ENDIAN_H2B_U32(x)			rba_BCL_Core_BitOps_SwapBytes(x)
#  define rba_BCL_Core_ENDIAN_B2H_U32(x)			rba_BCL_Core_BitOps_SwapBytes(x)
#  define rba_BCL_Core_ENDIAN_H2L_IU32(x)			(x)
#  define rba_BCL_Core_ENDIAN_L2H_IU32(x)			(x)
#  define rba_BCL_Core_ENDIAN_H2B_IU32(x)			rba_BCL_Core_ENDIAN_SWAPBYTES_U32(x)
#  define rba_BCL_Core_ENDIAN_B2H_IU32(x)			rba_BCL_Core_ENDIAN_SWAPBYTES_U32(x)

#else /* (rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE == 1) */
#  error One of rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE and rba_BCL_CONFIG_ARCH_ENDIAN_BIG has to be set.
#  error Fix your configuration!

#endif /* (rba_BCL_CONFIG_ARCH_ENDIAN_LITTLE == 1) */



/*!
 * \brief Write #uint8[2] array to #uint16 in big endian byte order.
 *	\param[in] src_pau8		Input array of type #uint8[2].
 *	\param[out] dst_u16		Destination #uint16 symbol.
 *
 * This macro will write the arbitrarily-aligned #uint8[2] array at \a src_pau8
 * to the #uint16 value \a dst_u16 in big endian byte order.
 */
#define rba_BCL_Core_ENDIAN_B2H_AU8_U16( src_pau8, dst_u16 )			\
	do {														\
		(dst_u16) =	 (uint16)((uint16)((src_pau8)[0]) << 8U);	\
		(dst_u16) += (uint16)((src_pau8)[1]);					\
	} while (FALSE)



#endif /* RBA_BCL_CORE_ENDIAN_H */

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