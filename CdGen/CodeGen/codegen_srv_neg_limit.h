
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


#ifndef _CODEGEN_SRV_NEG_LIMIT_H
#define _CODEGEN_SRV_NEG_LIMIT_H

/* Neg_limit_*_s8	*/
#define Neg_limit_s8_s8(x)                       SrvB_Neg_S32_S8((sint32)(x))	 /* needless */
#define Neg_limit_u8_s8(x)                       SrvB_Neg_U32_S8((uint32)(x))
#define Neg_limit_s16_s8(x)                      SrvB_Neg_S32_S8((sint32)(x))
#define Neg_limit_u16_s8(x)                      SrvB_Neg_U32_S8((uint32)(x))
#define Neg_limit_s32_s8(x)                      SrvB_Neg_S32_S8((x))
#define Neg_limit_u32_s8(x)                      SrvB_Neg_U32_S8((x))

/* Neg_limit_*_u8	*/
#define Neg_limit_s8_u8(x)                       SrvB_Neg_S32_U8((sint32)(x))
#define Neg_limit_s16_u8(x)                      SrvB_Neg_S32_U8((sint32)(x))
#define Neg_limit_s32_u8(x)                      SrvB_Neg_S32_U8((x))

/* Neg_limit_s16_*	*/
#define Neg_limit_s16_s16(x)                     SrvB_Neg_S32_S16((sint32)(x))	  /* needless */
#define Neg_limit_u16_s16(x)                     SrvB_Neg_U32_S16((uint32)(x))
#define Neg_limit_s32_s16(x)                     SrvB_Neg_S32_S16((x))
#define Neg_limit_u32_s16(x)                     SrvB_Neg_U32_S16((x))

/* Neg_limit_u16_*	*/
#define Neg_limit_s8_u16(x)                      SrvB_Neg_S32_U16((sint32)(x))
#define Neg_limit_s16_u16(x)                     SrvB_Neg_S32_U16((sint32)(x))
#define Neg_limit_s32_u16(x)                     SrvB_Neg_S32_U16((x))

/* Neg_limit_s32_*	*/
#define Neg_limit_s32_s32(x)                     SrvB_Neg_S32_S32((x))
#define Neg_limit_u32_s32(x)                     SrvB_Neg_U32_S32((x))

/* Neg_limit_u32_*	*/
#define Neg_limit_s8_u32(x)                      SrvB_Neg_S32_U32((sint32)(x))
#define Neg_limit_s16_u32(x)                     SrvB_Neg_S32_U32((sint32)(x))
#define Neg_limit_s32_u32(x)                     SrvB_Neg_S32_U32((x))

#endif /* _CODEGEN_SRV_NEG_LIMIT_H */
