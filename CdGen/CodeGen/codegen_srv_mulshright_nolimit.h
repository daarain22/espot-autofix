/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 * $FDEF______:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 ***************************************************************************************************
</RBHead>*/

/*************************************************************************/
/*                                                                       */
/*                                                                       */
/*                   Adapter for code generated files                    */
/*             maps generated funtion call to suited services            */
/*                                                                       */
/*                                                                       */
/*************************************************************************/

#ifndef _CODEGEN_SRV_MULSHRIGHT_NOLIMIT_H
#define _CODEGEN_SRV_MULSHRIGHT_NOLIMIT_H

/*********************************************************************************/
/* Multiplication with additional right shift (no limitation) */
/*********************************************************************************/

/* unlimited mulShiftRight s8, result is s16 */
#define MulShRight_NOLIMIT_s8s16_s16(x, y, shift)   ((sint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s8u16_s16(x, y, shift)   ((sint16)(((sint32)(x) * (sint32)(y)) >> (shift)))

/* unlimited mulShiftRight u8, result is s16 */
#define MulShRight_NOLIMIT_u8s16_s16(x, y, shift)   ((sint16)(((sint32)(y) * (sint32)(x)) >> (shift)))
#define MulShRight_NOLIMIT_u8u16_s16(x, y, shift)   ((sint16)(((uint32)(x) * (uint32)(y)) >> (shift)))

/* unlimited mulShiftRight s16, result is s16 */
#define MulShRight_NOLIMIT_s16s8_s16(x, y, shift)   ((sint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s16u8_s16(x, y, shift)   ((sint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s16s16_s16(x, y, shift)  ((sint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s16u16_s16(x, y, shift)  ((sint16)(((sint32)(x) * (sint32)(y)) >> (shift)))

/* unlimited mulShiftRight u16, result is s16 */
#define MulShRight_NOLIMIT_u16s8_s16(x, y, shift)   ((sint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16u8_s16(x, y, shift)   ((sint16)(((uint32)(x) * (uint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16s16_s16(x, y, shift)  ((sint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16u16_s16(x, y, shift)  ((sint16)(((uint32)(x) * (uint32)(y)) >> (shift)))

/* unlimited mulShiftRight s8, result is u16 */
#define MulShRight_NOLIMIT_s8s16_u16(x, y, shift)   ((uint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s8u16_u16(x, y, shift)   ((uint16)(((sint32)(x) * (sint32)(y)) >> (shift)))

/* unlimited mulShiftRight u8, result is u16 */
#define MulShRight_NOLIMIT_u8s16_u16(x, y, shift)   ((uint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u8u16_u16(x, y, shift)   ((uint16)(((uint32)(x) * (uint32)(y)) >> (shift)))

/* unlimited mulShiftRight s16, result is u16 */
#define MulShRight_NOLIMIT_s16s8_u16(x, y, shift)   ((uint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s16u8_u16(x, y, shift)   ((uint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s16s16_u16(x, y, shift)  ((uint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s16u16_u16(x, y, shift)  ((uint16)(((sint32)(x) * (sint32)(y)) >> (shift)))

/* unlimited mulShiftRight u16, result is u16 */
#define MulShRight_NOLIMIT_u16s8_u16(x, y, shift)   ((uint16)(((uint32)(x) * (uint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16u8_u16(x, y, shift)   ((uint16)(((uint32)(x) * (uint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16s16_u16(x, y, shift)  ((uint16)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16u16_u16(x, y, shift)  ((uint16)(((uint32)(x) * (uint32)(y)) >> (shift)))

/* unlimited mulShiftRight s8, result is s32 */
#define MulShRight_NOLIMIT_s8s16_s32(x, y, shift)   ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s8u16_s32(x, y, shift)   ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))

/* unlimited mulShiftRight u8, result is s32 */
#define MulShRight_NOLIMIT_u8s16_s32(x, y, shift)   ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u8u16_s32(x, y, shift)   ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))

/* unlimited mulShiftRight s16, result is s32 */
#define MulShRight_NOLIMIT_s16s8_s32(x, y, shift)   ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s16u8_s32(x, y, shift)   ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s16s16_s32(x, y, shift)  ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_s16u16_s32(x, y, shift)  ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))

/* unlimited mulShiftRight u16, result is s32 */
#define MulShRight_NOLIMIT_u16s8_s32(x, y, shift)   ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16u8_s32(x, y, shift)   ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16s16_s32(x, y, shift)  ((sint32)(((sint32)(x) * (sint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16u16_s32(x, y, shift)	((sint32)(((uint32)(x) * (uint32)(y)) >> (shift)))

/* unlimited mulShiftRight u8, result is u32 */
#define MulShRight_NOLIMIT_u8u16_u32(x, y, shift)   ((uint32)(((uint32)(x) * (uint32)(y)) >> (shift)))

/* unlimited mulShiftRight u16, result is u32 */
#define MulShRight_NOLIMIT_u16u8_u32(x, y, shift)   ((uint32)(((uint32)(x) * (uint32)(y)) >> (shift)))
#define MulShRight_NOLIMIT_u16u16_u32(x, y, shift)  ((uint32)(((uint32)(x) * (uint32)(y)) >> (shift)))

/*EBY-728*/


/* MulShRight_NOLIMIT_s32*_s32 */
#define MulShRight_NOLIMIT_s32u16_s32(x, y, n)	\
        SrvB_MulShRight_S32S32_S32((sint32)(x), (sint32)(y), (n))

#define MulShRight_NOLIMIT_s32s16_s32(x, y, n)	\
        SrvB_MulShRight_S32S32_S32((sint32)(x), (sint32)(y), (n))
		
/*EBY-807*/
#define MulShRight_NOLIMIT_u32u8_u32(x, y, n)	\
		SrvB_MulShRight_U32U32_U32((uint32)(x), (uint32)(y), (n))
		
#define MulShRight_NOLIMIT_s32s32_s32(x, y, n)	\
		SrvB_MulShRight_S32S32_S32((sint32)(x), (sint32)(y), (n))
		
#define MulShRight_NOLIMIT_u8u32_u16(x, y, n)	\
		SrvB_MulShRight_U32U32_U16((uint32)(x), (uint32)(y), (n))

#define MulShRight_NOLIMIT_u32u8_u16(x, y, n)	\
		SrvB_MulShRight_U32U32_U16((uint32)(x), (uint32)(y), (n))
		
#endif /* _CODEGEN_SRV_MULSHRIGHT_NOLIMIT_H */

