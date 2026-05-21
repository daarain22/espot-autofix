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

#ifndef _CODEGEN_SRV_MULDIV_NOLIMIT_H
#define _CODEGEN_SRV_MULDIV_NOLIMIT_H

/*********************************************************************************/
/* Multiplication with additional division (no limitation) */
/*********************************************************************************/

/* limited MultiplicationDivision,  result is s16 */

#define MulDiv_NOLIMIT_s8s16s8_s16(x, y, z)     (MulDiv_limit_s8s16s8_s16((x), (y), (z))) /* limiting routine (less code) */
#define MulDiv_NOLIMIT_s8s16s16_s16(x, y, z)    (MulDiv_limit_s8s16s16_s16((x), (y), (z))) /* limiting routine (less code) */

#define MulDiv_NOLIMIT_s16s8s8_s16(x, y, z)     (MulDiv_limit_s16s8s8_s16((x), (y), (z))) /* limiting routine (less code) */
#define MulDiv_NOLIMIT_s16s8s16_s16(x, y, z)    (MulDiv_limit_s16s8s16_s16((x), (y), (z))) /* limiting routine (less code) */

#define MulDiv_NOLIMIT_s16s16s8_s16(x, y, z)    (MulDiv_limit_s16s16s8_s16((x), (y), (z))) /* limiting routine (less code) */
#define MulDiv_NOLIMIT_s16s16s16_s16(x, y, z)   (MulDiv_limit_s16s16s16_s16((x), (y), (z))) /* limiting routine (less code) */

/* limited MultiplicationDivision,  result is u16 */
#define MulDiv_NOLIMIT_u8u16u8_u16(x, y, z)     (MulDiv_limit_u16u16u16_u16((x), (y), (z)))   /* limiting routine (less code) */
#define MulDiv_NOLIMIT_u8u16u16_u16(x, y, z)    (MulDiv_limit_u16u16u16_u16((x), (y), (z)))   /* limiting routine (less code) */

#define MulDiv_NOLIMIT_u16u8u8_u16(x, y, z)     (MulDiv_limit_u16u16u16_u16((x), (y), (z)))   /* limiting routine (less code) */
#define MulDiv_NOLIMIT_u16u8u16_u16(x, y, z)    (MulDiv_limit_u16u16u16_u16((x), (y), (z)))   /* limiting routine (less code) */

#define MulDiv_NOLIMIT_u16u16u8_u16(x, y, z)    (MulDiv_limit_u16u16u16_u16((x), (y), (z)))   /* limiting routine (less code) */
#define MulDiv_NOLIMIT_u16u16u16_u16(x, y, z)   (MulDiv_limit_u16u16u16_u16((x), (y), (z)))   /* limiting routine (less code) */

/*EBY-807*/
#define MulDiv_NOLIMIT_s32u8u16_s32(x, y, z)    (MulDiv_limit_s32u8u16_s32((x), (y), (z)))   /* limiting routine (less code) */
#define MulDiv_NOLIMIT_u32u32u32_u32(x, y, z)   (MulDiv_limit_u32u32u32_u32((x), (y), (z)))   /* limiting routine (less code) */
#define MulDiv_NOLIMIT_s32s8s16_s32(x, y, z)    (MulDiv_limit_s32s8s16_s32((x), (y), (z)))   /* limiting routine (less code) */
#define MulDiv_NOLIMIT_s16s32s32_s32(x, y, z)   (MulDiv_limit_s16s32s32_s32((x), (y), (z)))   /* limiting routine (less code) */
#define MulDiv_NOLIMIT_s32s8s8_s32(x, y, z)     (MulDiv_limit_s32s8s8_s32((x), (y), (z)))   /* limiting routine (less code) */

#endif /* _CODEGEN_SRV_MULDIV_NOLIMIT_H */

