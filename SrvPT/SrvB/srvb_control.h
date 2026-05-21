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

#ifndef _SRVB_CONTROL_H
#define _SRVB_CONTROL_H

/* Structure for Rainflow Counter functionalities */
typedef struct
{
sint32 *InputBuf_ps32;
uint8   BufPos_u8;
sint32 *OutputBuf_ps32; 
uint16  dt_u16;
bool   Process_end_b; 
bool   Input_off_b;   
}SrvB_RainFlowParam_t;


/* SRVB_COUNTERU8SET_LOCATION ************************************************/
#if   (SRVB_COUNTERU8SET_LOCATION == SRVB_LOCATION_CACHED)

    extern void SrvB_CounterU8Set(uint8* const Counter_cpu8, uint8 Val_u8);

#elif (SRVB_COUNTERU8SET_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_CounterU8Set SrvB_CounterU8Set_inline

#elif (SRVB_COUNTERU8SET_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvB_CounterU8Set(uint8* const Counter_cpu8, uint8 Val_u8));

#else
    #error >>>> 'Configuration for SrvB_CounterU8Set not supported'

/* SRVB_COUNTERU8SET_LOCATION */
#endif


/* SRVB_COUNTERU16SET_LOCATION ************************************************/
#if   (SRVB_COUNTERU16SET_LOCATION == SRVB_LOCATION_CACHED)

    extern void SrvB_CounterU16Set(uint16* const Counter_cpu16, uint16 Val_u16);

#elif (SRVB_COUNTERU16SET_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_CounterU16Set SrvB_CounterU16Set_inline

#elif (SRVB_COUNTERU16SET_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvB_CounterU16Set(uint16* const Counter_cpu16, uint16 Val_u16));

#else
    #error >>>> 'Configuration for SrvB_CounterU16Set not supported'

/* SRVB_COUNTERU16SET_LOCATION */
#endif


/* SRVB_COUNTERU32SET_LOCATION ************************************************/
#if   (SRVB_COUNTERU32SET_LOCATION == SRVB_LOCATION_CACHED)

    extern void SrvB_CounterU32Set(uint32* const Counter_cpu32, uint32 Val_u32);

#elif (SRVB_COUNTERU32SET_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_CounterU32Set SrvB_CounterU32Set_inline

#elif (SRVB_COUNTERU32SET_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvB_CounterU32Set(uint32* const Counter_cpu32, uint32 Val_u32));

#else
    #error >>>> 'Configuration for SrvB_CounterU32Set not supported'

/* SRVB_COUNTERU32SET_LOCATION */
#endif

/* SRVB_RAINFLOWCOUNTER_S32_B_LOCATION */
#if   (SRVB_RAINFLOWCOUNTER_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_RainFlowCounter_S32_B(sint32 Input_s32, SrvB_RainFlowParam_t *RfParam_pst);

#elif (SRVB_RAINFLOWCOUNTER_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #error >>>>'The function SrvB_RainFlowCounter_S32_B can\'t be inlined: Configuration not supported'

#elif (SRVB_RAINFLOWCOUNTER_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_RainFlowCounter_S32_B(sint32 Input_s32, SrvB_RainFlowParam_t *RfParam_pst));
#else
    #error >>>>'Configuration for SrvB_RainFlowCounter_S32_B not supported'

/* SRVB_RAINFLOWCOUNTER_S32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTLRE_U32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLRE_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLRE_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLRE_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLRE_U32_B SrvB_SwitchHystLRE_U32_B_inline

#elif (SRVB_SWITCHHYSTLRE_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLRE_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLRE_U32_B is not supported'

/* SRVB_SWITCHHYSTLRE_U32_B_LOCATION */
#endif



/* SRVB_SWITCHHYSTLER_U32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLER_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLER_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLER_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLER_U32_B SrvB_SwitchHystLER_U32_B_inline

#elif (SRVB_SWITCHHYSTLER_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLER_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLER_U32_B is not supported'

/* SRVB_SWITCHHYSTLER_U32_B_LOCATION */
#endif

/* SRVB_SWITCHHYSTLERI_U32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLERI_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLERI_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLERI_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLERI_U32_B SrvB_SwitchHystLERI_U32_B_inline

#elif (SRVB_SWITCHHYSTLERI_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLERI_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLERI_U32_B is not supported'

/* SRVB_SWITCHHYSTLERI_U32_B_LOCATION */
#endif

/* SRVB_SWITCHHYSTLREI_U32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLREI_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLREI_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLREI_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLREI_U32_B SrvB_SwitchHystLREI_U32_B_inline

#elif (SRVB_SWITCHHYSTLREI_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLREI_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Rsp_u32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLREI_U32_B is not supported'

/* SRVB_SWITCHHYSTLREI_U32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTLED_U32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLED_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLED_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Delta_u32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLED_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLED_U32_B SrvB_SwitchHystLED_U32_B_inline

#elif (SRVB_SWITCHHYSTLED_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLED_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Delta_u32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLED_U32_B is not supported'

/* SRVB_SWITCHHYSTLED_U32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTLDE_U32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLDE_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLDE_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Delta_u32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLDE_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLDE_U32_B SrvB_SwitchHystLDE_U32_B_inline

#elif (SRVB_SWITCHHYSTLDE_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLDE_U32_B(uint32 X_u32, uint32 Lsp_u32, uint32 Delta_u32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLDE_U32_B is not supported'

/* SRVB_SWITCHHYSTLDE_U32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTDER_U32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTDER_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystDER_U32_B(uint32 X_u32, uint32 Delta_u32, uint32 Rsp_u32, bool * State_pb);

#elif (SRVB_SWITCHHYSTDER_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystDER_U32_B SrvB_SwitchHystDER_U32_B_inline

#elif (SRVB_SWITCHHYSTDER_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystDER_U32_B(uint32 X_u32, uint32 Delta_u32, uint32 Rsp_u32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystDER_U32_B is not supported'

/* SRVB_SWITCHHYSTDER_U32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTDRE_U32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTDRE_U32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystDRE_U32_B(uint32 X_u32, uint32 Delta_u32, uint32 Rsp_u32, bool * State_pb);

#elif (SRVB_SWITCHHYSTDRE_U32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystDRE_U32_B SrvB_SwitchHystDRE_U32_B_inline

#elif (SRVB_SWITCHHYSTDRE_U32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystDRE_U32_B(uint32 X_u32, uint32 Delta_u32, uint32 Rsp_u32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystDRE_U32_B is not supported'

/* SRVB_SWITCHHYSTDRE_U32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTLRE_S32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLRE_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLRE_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLRE_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLRE_S32_B SrvB_SwitchHystLRE_S32_B_inline

#elif (SRVB_SWITCHHYSTLRE_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLRE_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLRE_S32_B is not supported'

/* SRVB_SWITCHHYSTLRE_S32_B_LOCATION */
#endif



/* SRVB_SWITCHHYSTLER_S32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLER_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLER_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLER_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLER_S32_B SrvB_SwitchHystLER_S32_B_inline

#elif (SRVB_SWITCHHYSTLER_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLER_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLER_S32_B is not supported'

/* SRVB_SWITCHHYSTLER_S32_B_LOCATION */
#endif

/* SRVB_SWITCHHYSTLERI_S32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLERI_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLERI_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLERI_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLERI_S32_B SrvB_SwitchHystLERI_S32_B_inline

#elif (SRVB_SWITCHHYSTLERI_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLERI_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLERI_S32_B is not supported'

/* SRVB_SWITCHHYSTLERI_S32_B_LOCATION */
#endif

/* SRVB_SWITCHHYSTLREI_S32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLREI_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLREI_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLREI_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLREI_S32_B SrvB_SwitchHystLREI_S32_B_inline

#elif (SRVB_SWITCHHYSTLREI_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLREI_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Rsp_s32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLREI_S32_B is not supported'

/* SRVB_SWITCHHYSTLREI_S32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTLED_S32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLED_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLED_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Delta_s32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLED_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLED_S32_B SrvB_SwitchHystLED_S32_B_inline

#elif (SRVB_SWITCHHYSTLED_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLED_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Delta_s32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLED_S32_B is not supported'

/* SRVB_SWITCHHYSTLED_S32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTLDE_S32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTLDE_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystLDE_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Delta_s32, bool * State_pb);

#elif (SRVB_SWITCHHYSTLDE_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystLDE_S32_B SrvB_SwitchHystLDE_S32_B_inline

#elif (SRVB_SWITCHHYSTLDE_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystLDE_S32_B(sint32 X_s32, sint32 Lsp_s32, sint32 Delta_s32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystLDE_S32_B is not supported'

/* SRVB_SWITCHHYSTLDE_S32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTDER_S32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTDER_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystDER_S32_B(sint32 X_s32, sint32 Delta_s32, sint32 Rsp_s32, bool * State_pb);

#elif (SRVB_SWITCHHYSTDER_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystDER_S32_B SrvB_SwitchHystDER_S32_B_inline

#elif (SRVB_SWITCHHYSTDER_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystDER_S32_B(sint32 X_s32, sint32 Delta_s32, sint32 Rsp_s32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystDER_S32_B is not supported'

/* SRVB_SWITCHHYSTDER_S32_B_LOCATION */
#endif


/* SRVB_SWITCHHYSTDRE_S32_B_LOCATION ************************************************/
#if (SRVB_SWITCHHYSTDRE_S32_B_LOCATION == SRVB_LOCATION_CACHED)

    extern bool SrvB_SwitchHystDRE_S32_B(sint32 X_s32, sint32 Delta_s32, sint32 Rsp_s32, bool * State_pb);

#elif (SRVB_SWITCHHYSTDRE_S32_B_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_SwitchHystDRE_S32_B SrvB_SwitchHystDRE_S32_B_inline

#elif (SRVB_SWITCHHYSTDRE_S32_B_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvB_SwitchHystDRE_S32_B(sint32 X_s32, sint32 Delta_s32, sint32 Rsp_s32, bool * State_pb));

#else
    #error >>>> 'Configuration for SrvB_SwitchHystDRE_S32_B is not supported'

/* SRVB_SWITCHHYSTDRE_S32_B_LOCATION */
#endif


/* _SRVB_CONTROL_H */
#endif

