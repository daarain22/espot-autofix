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

#ifndef _SRVB_STAT_H
#define _SRVB_STAT_H

/*
 ***********************************************************************************************************************
 * Typedefinitions
 ***********************************************************************************************************************
 */


 /* specialised struct, used in SrvB_AveragSliding_S16 */
typedef struct
{
  sint32  sum_s32;
  uint8   N_u8;
  sint16 *beg_ps16;
  sint16 *end_ps16;
  sint16 *act_ps16;
} SrvB_AvrgsldngS16_t;


/* specialised struct, used in SrvB_AveragSliding_S32*/
typedef struct
{
  sint64  sum_s64;
  uint8   N_u8;
  sint32 *beg_ps32;
  sint32 *end_ps32;
  sint32 *act_ps32;
} SrvB_AvrgsldngS32_t;

 
/* SRVB_AVERAGESLIDING_S16_LOCATION **********************************************************************************/
#if (SRVB_AVERAGESLIDING_S16_LOCATION == SRVB_LOCATION_CACHED)

    extern sint16 SrvB_AverageSliding_S16(SrvB_AvrgsldngS16_t *const Struct_cpst, sint16 Inp_s16);

#elif (SRVB_AVERAGESLIDING_S16_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_AverageSliding_S16 SrvB_AverageSliding_S16_inline

#elif (SRVB_AVERAGESLIDING_S16_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint16 SrvB_AverageSliding_S16(SrvB_AvrgsldngS16_t *const Struct_cpst, sint16 Inp_s16));

#else
    #error >>>> 'Configuration for SrvB_AverageSliding_S16 is not supported'

/* SRVB_AVERAGESLIDING_S16_LOCATION */
#endif


/* SRVB_AVERAGESLIDING_S32_LOCATION **********************************************************************************/
#if (SRVB_AVERAGESLIDING_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_AverageSliding_S32(SrvB_AvrgsldngS32_t *const Struct_cpst, sint32 Inp_s32);

#elif (SRVB_AVERAGESLIDING_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_AverageSliding_S32 SrvB_AverageSliding_S32_inline

#elif (SRVB_AVERAGESLIDING_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_AverageSliding_S32(SrvB_AvrgsldngS32_t *const Struct_cpst, sint32 Inp_s32));

#else
    #error >>>> 'Configuration for SrvB_AverageSliding_S32 is not supported'

/* SRVB_AVERAGESLIDING_S32_LOCATION */
#endif


/*** SRVB_NEG_S32_S32_LOCATION ***/
#if (SRVB_NEG_S32_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_Neg_S32_S32(sint32 X_s32);

#elif (SRVB_NEG_S32_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Neg_S32_S32 SrvB_Neg_S32_S32_inline

#elif (SRVB_NEG_S32_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_Neg_S32_S32(sint32 X_s32));

#else
    #error >>>> 'Configuration for SrvB_Neg_S32_S32 is not supported'

/* SRVB_NEG_S32_S32_LOCATION */
#endif

/*** SRVB_NEG_S32_S16_LOCATION ***/
#if (SRVB_NEG_S32_S16_LOCATION == SRVB_LOCATION_CACHED)

    extern sint16 SrvB_Neg_S32_S16(sint32 X_s32);

#elif (SRVB_NEG_S32_S16_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Neg_S32_S16 SrvB_Neg_S32_S16_inline

#elif (SRVB_NEG_S32_S16_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint16 SrvB_Neg_S32_S16(sint32 X_s32));

#else
    #error >>>> 'Configuration for SrvB_Neg_S32_S16 is not supported'

/* SRVB_NEG_S32_S16_LOCATION */
#endif

/*** SRVB_NEG_S32_S8_LOCATION ***/
#if (SRVB_NEG_S32_S8_LOCATION == SRVB_LOCATION_CACHED)

    extern sint8 SrvB_Neg_S32_S8(sint32 X_s32);

#elif (SRVB_NEG_S32_S8_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Neg_S32_S8 SrvB_Neg_S32_S8_inline

#elif (SRVB_NEG_S32_S8_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint8 SrvB_Neg_S32_S8(sint32 X_s32));

#else
    #error >>>> 'Configuration for SrvB_Neg_S32_S8 is not supported'

/* SRVB_NEG_S32_S8_LOCATION */
#endif

/*** SRVB_NEG_S32_U16_LOCATION ***/
#if (SRVB_NEG_S32_U16_LOCATION == SRVB_LOCATION_CACHED)

    extern uint16 SrvB_Neg_S32_U16(sint32 X_s32);

#elif (SRVB_NEG_S32_U16_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Neg_S32_U16 SrvB_Neg_S32_U16_inline

#elif (SRVB_NEG_S32_U16_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint16 SrvB_Neg_S32_U16(sint32 X_s32));

#else
    #error >>>> 'Configuration for SrvB_Neg_S32_U16 is not supported'

/* SRVB_NEG_S32_U16_LOCATION */
#endif

/*** SRVB_NEG_S32_U32_LOCATION ***/
#if (SRVB_NEG_S32_U32_LOCATION == SRVB_LOCATION_CACHED)

    extern uint32 SrvB_Neg_S32_U32(sint32 X_s32);

#elif (SRVB_NEG_S32_U32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Neg_S32_U32 SrvB_Neg_S32_U32_inline

#elif (SRVB_NEG_S32_U32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint32 SrvB_Neg_S32_U32(sint32 X_s32));

#else
    #error >>>> 'Configuration for SrvB_Neg_S32_U32 is not supported'

/* SRVB_NEG_S32_U32_LOCATION */
#endif

/*** SRVB_NEG_S32_U8_LOCATION ***/
#if (SRVB_NEG_S32_U8_LOCATION == SRVB_LOCATION_CACHED)

    extern uint8 SrvB_Neg_S32_U8(sint32 X_s32);

#elif (SRVB_NEG_S32_U8_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Neg_S32_U8 SrvB_Neg_S32_U8_inline

#elif (SRVB_NEG_S32_U8_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern uint8 SrvB_Neg_S32_U8(sint32 X_s32));

#else
    #error >>>> 'Configuration for SrvB_Neg_S32_U8 is not supported'

/* SRVB_NEG_S32_U8_LOCATION */
#endif

/*** SRVB_NEG_U32_S32_LOCATION ***/
#if (SRVB_NEG_U32_S32_LOCATION == SRVB_LOCATION_CACHED)

    extern sint32 SrvB_Neg_U32_S32(uint32 X_u32);

#elif (SRVB_NEG_U32_S32_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Neg_U32_S32 SrvB_Neg_U32_S32_inline

#elif (SRVB_NEG_U32_S32_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvB_Neg_U32_S32(uint32 X_u32));

#else
    #error >>>> 'Configuration for SrvB_Neg_U32_S32 is not supported'

/* SRVB_NEG_U32_S32_LOCATION */
#endif


/*** SRVB_NEG_U32_S16_LOCATION ***/
#if (SRVB_NEG_U32_S16_LOCATION == SRVB_LOCATION_CACHED)

    extern sint16 SrvB_Neg_U32_S16(uint32 X_u32);

#elif (SRVB_NEG_U32_S16_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Neg_U32_S16 SrvB_Neg_U32_S16_inline

#elif (SRVB_NEG_U32_S16_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint16 SrvB_Neg_U32_S16(uint32 X_u32));

#else
    #error >>>> 'Configuration for SrvB_Neg_U32_S16 is not supported'

/* SRVB_NEG_U32_S16_LOCATION */
#endif


/*** SRVB_NEG_U32_S8_LOCATION ***/
#if (SRVB_NEG_U32_S8_LOCATION == SRVB_LOCATION_CACHED)

    extern sint8 SrvB_Neg_U32_S8(uint32 X_u32);

#elif (SRVB_NEG_U32_S8_LOCATION == SRVB_LOCATION_INLINE)

    #define SrvB_Neg_U32_S8 SrvB_Neg_U32_S8_inline

#elif (SRVB_NEG_U32_S8_LOCATION == SRVB_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint8 SrvB_Neg_U32_S8(uint32 X_u32));

#else
    #error >>>> 'Configuration for SrvB_Neg_U32_S8 is not supported'

/* SRVB_NEG_U32_S8_LOCATION */
#endif


/* _SRVB_STAT_H */
#endif
