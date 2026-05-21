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
 * $Name______:rba_BCL_Core_types$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/* ----------------------------------------------------------------------------
 * Auto-generated export source -- DO NOT MODIFY
 * Source: include/core/types.h
 */
/*****************************************************************
 * $Id: 4001e9df4b6b0fe679ac5d497e881d5f1259093f $
 */
/*!
 * \file
 * \brief BCL standard platform type definitions.
 * 
 * \author Robert Szerwinski, CR/AEA, Robert Bosch GmbH
 *         <robert.szerwinski@bosch.com>
 *
 * This header file contains the definition of some standard types and values
 * that are used throughout the library.
 * Most of them are part of StdC nowadays, but some compilers and platforms
 * may use different types or define them using other names, especially when
 * only supporting ANSI C.
 *
 * Thus, this file needs to be adapted to customer's needs.
 *
 * The following type definitions fit to both _ILP32 and
 * _LP64 formats.
 *
 * sizeof(*)	uchar	ushort	uint	ulong	ulonglong	void*
 * ------------------------------------------------------------
 * _ILP32		1		2		4		4		8			4
 * _LP64		1		2		4		8		8			8
 * ------------------------------------------------------------
 * Our type		uint8	uint16	uint32	size_t	rba_BCL_uint64		-
 *
 * Note that unsigned long long may be invalid on some platforms,
 * but appears to work for GNU CC.
 *
 * Do not include this file directly, use core/common.h (or core/core.h for
 * public header files) instead.
 */
#ifndef	RBA_BCL_CORE_TYPES_H
#define	RBA_BCL_CORE_TYPES_H


/* CDG-SMT/ESA1-Wz: complete content is changed */
#include "Platform_Types.h"

/* Import size_t */
#define __need_size_t
/* The stddef file can only be used if the resulting differences in type are explicitly
 * checked. Definitions of type that are incorrectly defined for the relevant HW variant will result in
 * SW that compiles/links but functions incorrectly e.g. size_t < 32-bits */
//#include <stddef.h>


/************************************************************
 * Type definitions
 */
/* commented CDG-SMT/ESA1-Wz
typedef unsigned char uint8;
typedef signed char sint8;
typedef unsigned short int uint16;
typedef signed short int sint16;
typedef unsigned int uint32;
typedef signed int sint32;
*/

#if (rba_BCL_CONFIG_ARCH_HAVE_UINT64 == 1)
	typedef unsigned long long int rba_BCL_uint64;
	typedef signed long long int rba_BCL_sint64;
#endif

/*! Common automotive definition of #boolean, e.g. from Autosar. */
/* typedef uint8 boolean; commented BEG-PT/ESB2-ByP */

/************************************************************
 * C preprocessor definitions
 */

/*! Maximum value of #size_t. */
#define rba_BCL_SIZE_MAX	((size_t)-1)


/*! Boolean value: #FALSE */
//#define FALSE	((boolean)0), commented CDG-SMT/ESA1-Wz
/*! Boolean value: #TRUE */
//#define TRUE	((boolean)1), commented CDG-SMT/ESA1-Wz


/************************************************************
 * Public declarations
 */

/************************************************************
 * Inline functions
 */


/* Default configuration for size_t */
#define  size_t  uint32
/* Alternative Configuration for size_t */
/* include C-Standard library stddef.h: #include <stddef.h> */
#endif /* RBA_BCL_CORE_TYPES_H */

/*
 * End of auto-generated export source ----------------------------------------
 */

 /*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.6.0.0; 0     28.11.2014 BRH4ABT
 *   rba_BCL_Core_types update for rba_BCL release AR40.6.0.0
 * 
 * AR40.4.1.0; 0     11.03.2014 SSL2ABT
 *   Implementation of signature generation/verification interface, BLC update
 * 
 * AR40.4.0.0; 1     09.01.2014 WWA2ABT
 *   Removal of stddef.h because of type conflicts (Size_t etc.)
 * 
 * AR40.4.0.0; 0     11.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.2.0.0; 0     02.05.2013 SW84FE
 *   Delivery version
 * 
 * AR40.1.1.0; 0     07.08.2012 SW84FE
 *   Configuration proposal for template rba_BCL_Core_types.h_tpl
 *   Proposal is adapted to Mx18_Make
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
