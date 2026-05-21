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

#ifndef _CODEGEN_SRV_LOGIC_H
#define _CODEGEN_SRV_LOGIC_H

/*************************************************************************/
/* EXOR (for < V3.0)                                                     */
/*************************************************************************/

#define EXOR_U8_out(x, y)                        ((uint8) EXOR_IMPL_out(x, y))
#define EXOR_U16_out(x, y)                       ((uint16)EXOR_IMPL_out(x, y))
#define EXOR_U32_out(x, y)                       ((uint32)EXOR_IMPL_out(x, y))
#define EXOR_S8_out(x, y)                        ((sint8) EXOR_IMPL_out(x, y))
#define EXOR_S16_out(x, y)                       ((sint16)EXOR_IMPL_out(x, y))
#define EXOR_S32_out(x, y)                       ((sint32)EXOR_IMPL_out(x, y))

#define EXOR_IMPL_out(x, y)                      ((x) ^ (y))

/*************************************************************************/
/* XOR (for >= V3.0)                                                     */
/*************************************************************************/

/* Gueltig ab V3.0 */
#define XOR_U8_out(x, y)                         ((uint8) XOR_IMPL_out(x, y))
#define XOR_U16_out(x, y)                        ((uint16)XOR_IMPL_out(x, y))
#define XOR_U32_out(x, y)                        ((uint32)XOR_IMPL_out(x, y))
#define XOR_S8_out(x, y)                         ((sint8) XOR_IMPL_out(x, y))
#define XOR_S16_out(x, y)                        ((sint16)XOR_IMPL_out(x, y))
#define XOR_S32_out(x, y)                        ((sint32)XOR_IMPL_out(x, y))

#define XOR_IMPL_out(x, y)                       (((x)&&(!(y))) || ((!(x))&&(y)))

#endif  /*#ifndef _CODEGEN_SRV_LOGIC_H*/
