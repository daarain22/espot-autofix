




/**
 ***************************************************************************************************
 * \moduledescription
 * Knock detection filter Calculation
 *
 * \scope  INTERN
 ***************************************************************************************************
 */


//#ifndef KNDET_MEMLAY_H_ModId   /* protection of doubleincluding */
//#define KNDET_MEMLAY_H_ModId


/*
 ***************************************************************************************************
 * Includes (import needed interfaces)
 ***************************************************************************************************
 */
#include "Mcu.h" /*include machine types*/


#ifdef KNDET_MEMLAY_START_SEC_512_ALIGNED
#undef KNDET_MEMLAY_START_SEC_512_ALIGNED
	#if (__GNUC__ >= 4)
	#pragma section ".bss.KnDet.a512" awB
	#else
	#pragma section .bss.KnDet.a512
	#endif
#endif

#ifdef KNDET_MEMLAY_STOP_SEC_512_ALIGNED
#undef KNDET_MEMLAY_STOP_SEC_512_ALIGNED
#pragma section
#endif

#ifdef KNDET_MEMLAY_START_SEC_8_ALIGNED
#undef KNDET_MEMLAY_START_SEC_8_ALIGNED
	#if (__GNUC__ >= 4)
	#pragma section ".bss.KnDet.a8" awB
	#else
	#pragma section .bss.KnDet.a8
	#endif
#endif

#ifdef KNDET_MEMLAY_STOP_SEC_8_ALIGNED
#undef KNDET_MEMLAY_STOP_SEC_8_ALIGNED
#pragma section
#endif

#ifdef KNDET_MEMLAY_START_SEC_CODE_FAST
#undef KNDET_MEMLAY_START_SEC_CODE_FAST
	#if (MCU_RB_MACHINE_FAM ==MCU_RB_IFX_UC1)
		#if (__GNUC__ >= 4)
		#pragma section ".text.KnDet.spram" ax
		#else
		#pragma section .text.KnDet.spram ax
		#endif
	#endif
	#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
		#if (__GNUC__ >= 4)
		#pragma section ".text_vle.spram" axv
		#else
		#pragma section .text.spram ax
		#endif
	#endif
#endif


#ifdef KNDET_MEMLAY_STOP_SEC_CODE_FAST
#undef KNDET_MEMLAY_STOP_SEC_CODE_FAST
#pragma section
#endif


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


 /*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

 /*
 ***************************************************************************************************
 * Variables (declaration of public variables)
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes (declaration of public functions)
 ***************************************************************************************************
 */


//#endif /* belongs to #ifndef KNDET_MEMLAY_H_ModId */
