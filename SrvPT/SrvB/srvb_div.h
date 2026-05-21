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

#ifndef _SRVB_DIV_H
#define _SRVB_DIV_H


/* SRVB_DIV_U64U32_U32_LOCATION ***************************************************************************************/
#if (SRVB_DIV_U64U32_U32_LOCATION == SRVB_LOCATION_CACHED)

    extern uint32 SrvB_Div_U64U32_U32(uint64 X_u64, uint32 Y_u32);

#elif (SRVB_DIV_U64U32_U32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Div_U64U32_U32 SrvB_Div_U64U32_U32_inline

#elif (SRVB_DIV_U64U32_U32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint32 SrvB_Div_U64U32_U32(uint64 X_u64, uint32 Y_u32));

#else
    #error >>>> 'Configuration for SrvB_Div_U64U32_U32 is not supported'

/* SRVB_DIV_U64U32_U32_LOCATION */
#endif


/* SRVB_DIV_U64S32_S32_LOCATION ***************************************************************************************/
#if (SRVB_DIV_U64S32_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_Div_U64S32_S32(uint64 X_u64, sint32 Y_s32);

#elif (SRVB_DIV_U64S32_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Div_U64S32_S32 SrvB_Div_U64S32_S32_inline

#elif (SRVB_DIV_U64S32_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_Div_U64S32_S32(uint64 X_u64, sint32 Y_s32));

#else
    #error >>>> 'Configuration for SrvB_Div_U64S32_S32 is not supported'

/* SRVB_DIV_U64S32_S32_LOCATION */
#endif


/* SRVB_DIV_U64S32_U32_LOCATION ***************************************************************************************/
#if (SRVB_DIV_U64S32_U32_LOCATION == SRVB_LOCATION_CACHED)

    extern uint32 SrvB_Div_U64S32_U32(uint64 X_u64, sint32 Y_s32);

#elif (SRVB_DIV_U64S32_U32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Div_U64S32_U32 SrvB_Div_U64S32_U32_inline

#elif (SRVB_DIV_U64S32_U32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint32 SrvB_Div_U64S32_U32(uint64 X_u64, sint32 Y_s32));

#else
    #error >>>> 'Configuration for SrvB_Div_U64S32_U32 is not supported'

/* SRVB_DIV_U64S32_U32_LOCATION */
#endif


/* SRVB_DIV_U64U32_S32_LOCATION ***************************************************************************************/
#if (SRVB_DIV_U64U32_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_Div_U64U32_S32(uint64 X_u64, uint32 Y_u32);

#elif (SRVB_DIV_U64U32_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Div_U64U32_S32 SrvB_Div_U64U32_S32_inline

#elif (SRVB_DIV_U64U32_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_Div_U64U32_S32(uint64 X_u64, uint32 Y_u32));

#else
    #error >>>> 'Configuration for SrvB_Div_U64U32_S32 is not supported'

/* SRVB_DIV_U64U32_S32_LOCATION */
#endif


/* SRVB_MOD_U32U32_U16_LOCATION ***************************************************************************************/
#if (SRVB_MOD_U32U32_U16_LOCATION == SRVB_LOCATION_CACHED)

    extern uint16 SrvB_Mod_U32U32_U16(uint32 X_u32, uint32 Y_u32);

#elif (SRVB_MOD_U32U32_U16_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Mod_U32U32_U16 SrvB_Mod_U32U32_U16_inline

#elif (SRVB_MOD_U32U32_U16_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint16 SrvB_Mod_U32U32_U16(uint32 X_u32, uint32 Y_u32));

#else
    #error >>>> 'Configuration for SrvB_Mod_U32U32_U16 is not supported'

/* SRVB_MOD_U32U32_U16_LOCATION */
#endif


/* SRVB_MOD_S32S32_S16_LOCATION ***************************************************************************************/
#if (SRVB_MOD_S32S32_S16_LOCATION == SRVB_LOCATION_CACHED)

    extern sint16 SrvB_Mod_S32S32_S16(sint32 X_s32, sint32 Y_s32);

#elif (SRVB_MOD_S32S32_S16_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Mod_S32S32_S16 SrvB_Mod_S32S32_S16_inline

#elif (SRVB_MOD_S32S32_S16_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint16 SrvB_Mod_S32S32_S16(sint32 X_s32, sint32 Y_s32));

#else
    #error >>>> 'Configuration for SrvB_Mod_S32S32_S16 is not supported'

/* SRVB_MOD_S32S32_S16_LOCATION */
#endif


/*  SRVB_MOD_U32U32_U8_LOCATION *****************************************************************************************/
#if (SRVB_MOD_U32U32_U8_LOCATION == SRVB_LOCATION_CACHED)

    extern uint8   SrvB_Mod_U32U32_U8(uint32 X_u32, uint32 Y_u32);

#elif (SRVB_MOD_U32U32_U8_LOCATION == SRVB_LOCATION_INLINE)

    #define  SrvB_Mod_U32U32_U8  SrvB_Mod_U32U32_U8_inline

#elif (SRVB_MOD_U32U32_U8_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint8   SrvB_Mod_U32U32_U8(uint32 X_u32, uint32 Y_u32));

#else
    #error >>>> 'Configuration for  SrvB_Mod_U32U32_U8 is not supported'

/*  SRVB_MOD_U32U32_U8_LOCATION */
#endif


/*  SRVB_MOD_S32S32_S8_LOCATION *****************************************************************************************/
#if (SRVB_MOD_S32S32_S8_LOCATION == SRVB_LOCATION_CACHED)

    extern sint8   SrvB_Mod_S32S32_S8(sint32 X_s32, sint32 Y_s32);

#elif (SRVB_MOD_S32S32_S8_LOCATION == SRVB_LOCATION_INLINE)

    #define  SrvB_Mod_S32S32_S8  SrvB_Mod_S32S32_S8_inline

#elif (SRVB_MOD_S32S32_S8_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint8   SrvB_Mod_S32S32_S8(sint32 X_s32, sint32 Y_s32));

#else
    #error >>>> 'Configuration for  SrvB_Mod_S32S32_S8 is not supported'

/*  SRVB_MOD_S32S32_S8_LOCATION */
#endif


/* _SRVB_DIV_H ********************************************************************************************************************/
#endif
