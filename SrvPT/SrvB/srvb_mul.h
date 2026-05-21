/*<RBHead>
 ************************************************************************* 
 *                                                                       * 
 *                      ROBERT BOSCH GMBH                                * 
 *                          STUTTGART                                    * 
 *                                                                       * 
 *          Alle Rechte vorbehalten - All rights reserved                * 
 *                                                                       * 
 ************************************************************************* 
																		    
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
 ************************************************************************* 
 </RBHead>*/

#ifndef _SRVB_MUL_H
#define _SRVB_MUL_H


/* SRVB_MULADD_S32S32S32_S16_LOCATION ************************************************/
#if (SRVB_MULADD_S32S32S32_S16_LOCATION == SRVB_LOCATION_CACHED)

    extern sint16 SrvB_MulAdd_S32S32S32_S16(sint32 X_s32, sint32 Y_s32, sint32 Z_s32);

#elif (SRVB_MULADD_S32S32S32_S16_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_MulAdd_S32S32S32_S16 SrvB_MulAdd_S32S32S32_S16_inline

#elif (SRVB_MULADD_S32S32S32_S16_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint16 SrvB_MulAdd_S32S32S32_S16(sint32 X_s32, sint32 Y_s32, sint32 Z_s32));

#else
    #error >>>> 'Configuration for SrvB_MulAdd_S32S32S32_S16 is not supported'

/* SRVB_MULADD_S32S32S32_S16_LOCATION */
#endif


/* SRVB_MULADD_U32U32U32_U16_LOCATION ************************************************/
#if (SRVB_MULADD_U32U32U32_U16_LOCATION == SRVB_LOCATION_CACHED)

    extern uint16 SrvB_MulAdd_U32U32U32_U16(uint32 X_u32, uint32 Y_u32, uint32 Z_u32);

#elif (SRVB_MULADD_U32U32U32_U16_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_MulAdd_U32U32U32_U16 SrvB_MulAdd_U32U32U32_U16_inline

#elif (SRVB_MULADD_U32U32U32_U16_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint16 SrvB_MulAdd_U32U32U32_U16(uint32 X_u32, uint32 Y_u32, uint32 Z_u32));

#else
    #error >>>> 'Configuration for SrvB_MulAdd_U32U32U32_U16 is not supported'

/* SRVB_MULADD_U32U32U32_U16_LOCATION */
#endif


/* SRVB_MULADD_S32S32S32_S32_LOCATION ************************************************/
#if (SRVB_MULADD_S32S32S32_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_MulAdd_S32S32S32_S32(sint32 X_s32, sint32 Y_s32, sint32 Z_s32);

#elif (SRVB_MULADD_S32S32S32_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_MulAdd_S32S32S32_S32 SrvB_MulAdd_S32S32S32_S32_inline

#elif (SRVB_MULADD_S32S32S32_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_MulAdd_S32S32S32_S32(sint32 X_s32, sint32 Y_s32, sint32 Z_s32));

#else
    #error >>>> 'Configuration for SrvB_MulAdd_S32S32S32_S32 is not supported'

/* SRVB_MULADD_S32S32S32_S32_LOCATION */
#endif


/* SRVB_MULADD_U32U32U32_U32_LOCATION ************************************************/
#if (SRVB_MULADD_U32U32U32_U32_LOCATION == SRVB_LOCATION_CACHED)

    extern uint32 SrvB_MulAdd_U32U32U32_U32(uint32 X_u32, uint32 Y_u32, uint32 Z_u32);

#elif (SRVB_MULADD_U32U32U32_U32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_MulAdd_U32U32U32_U32 SrvB_MulAdd_U32U32U32_U32_inline

#elif (SRVB_MULADD_U32U32U32_U32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint32 SrvB_MulAdd_U32U32U32_U32(uint32 X_u32, uint32 Y_u32, uint32 Z_u32));

#else
    #error >>>> 'Configuration for SrvB_MulAdd_U32U32U32_U32 is not supported'

/* SRVB_MULADD_U32U32U32_U32_LOCATION */
#endif

/* SRVB_Z425_MULADD_S32S32S32_S32_LOCATION ************************************************/
#if (SRVB_Z425_MULADD_S32S32S32_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_z425_MulAdd_S32S32S32_S32(sint32 X_s32, sint32 Y_s32, sint32 Z_s32);

#elif (SRVB_Z425_MULADD_S32S32S32_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_z425_MulAdd_S32S32S32_S32 SrvB_z425_MulAdd_S32S32S32_S32_inline

#elif (SRVB_Z425_MULADD_S32S32S32_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_z425_MulAdd_S32S32S32_S32_inline(sint32 X_s32, sint32 Y_s32, sint32 Z_s32));

#else
    #error >>>> 'Configuration for SrvB_z425_MulAdd_S32S32S32_S32 is not supported'

/* SRVB_Z425_MULADD_S32S32S32_S32_LOCATION */
#endif


/* _SRVB_MUL_H */
#endif
