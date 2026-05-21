/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

#ifndef EFX_CFG_H
#define EFX_CFG_H

/*
 **********************************************************************************************************************
 * GetVersionInfo
 **********************************************************************************************************************
 */

/* Availability and activity of GetVersionInfo function */
#define EFX_VERSIONINFOAPI           STD_ON

/*
 **********************************************************************************************************************
 * Memory Configuration
 **********************************************************************************************************************
 */

/* Macro for code location           */
/* Do not change these macros        */
#define EFX_CFG_LOCATION_NORMAL      1
#define EFX_CFG_LOCATION_FAST        2
#define EFX_CFG_LOCATION_SLOW        3
#define EFX_CFG_LOCATION_INLINE      4

/*
 **********************************************************************************************************************
 * Switches for Optimizations 
 **********************************************************************************************************************
 */

/* Defines for optimization switches */
/* Do not change these macros        */
#define EFX_CFG_NOOPTIMIZATION       0
#define EFX_CFG_TCCOMMON             1
#define EFX_CFG_TC27XX               2
#define EFX_CFG_MPCCOMMON            3
#define EFX_CFG_MPCCUT2              4

/* Activation of specific optimization */
#define EFX_CFG_OPTIMIZATION          EFX_CFG_TC27XX

/*********************************************************************************************************************/

/* Modification of location of services                              */
/* values:     EFX_CFG_LOCATION_NORMAL                               */
/*                                 -  Location in normal flash       */
/*             EFX_CFG_LOCATION_FAST                                 */
/*                                 -  Location in fast flash         */
/*             EFX_CFG_LOCATION_SLOW                                 */
/*                                 -  Location in slow flash         */
/*             EFX_CFG_LOCATION_INLINE                               */
/*                                 -  Service is inlined             */

#define EFX_CFG_ADD_S64S32_S64_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ADD_S64S64_S64_LOCATION                    EFX_CFG_LOCATION_FAST
#define EFX_CFG_ADD_S64U32_S64_LOCATION                    EFX_CFG_LOCATION_FAST
#define EFX_CFG_ARCCOS_S16_U16_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ARCCOS_S32_U32_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ARCCOS_S8_U8_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ARCSIN_S16_S16_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ARCSIN_S32_S32_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ARCSIN_S8_S8_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ARRAY_AVERAGE_S16_S16_LOCATION             EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ARRAY_AVERAGE_S32_S32_LOCATION             EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_AVERAGE_S32_S32_LOCATION                   EFX_CFG_LOCATION_INLINE
#define EFX_CFG_CALCTEQ_S32_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_CALCTEQAPP_S32_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_CAST_S64_S32_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_CAST_S64_U32_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_CAST_U32_S64_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_COS_S16_S16_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_COS_S32_S32_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_COS_S8_S8_LOCATION                         EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_COUNTER_U16_U16_LOCATION                   EFX_CFG_LOCATION_INLINE
#define EFX_CFG_COUNTER_U32_U32_LOCATION                   EFX_CFG_LOCATION_INLINE
#define EFX_CFG_COUNTER_U8_U8_LOCATION                     EFX_CFG_LOCATION_INLINE
#define EFX_CFG_COUNTERSET_U16_LOCATION                    EFX_CFG_LOCATION_INLINE
#define EFX_CFG_COUNTERSET_U32_LOCATION                    EFX_CFG_LOCATION_INLINE
#define EFX_CFG_COUNTERSET_U8_LOCATION                     EFX_CFG_LOCATION_INLINE
#define EFX_CFG_CTRLSETLIMITS_LOCATION                     EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DEADTIME_S16_S16_LOCATION                  EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DEBOUNCE_U8_U8_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DEBOUNCEINIT_LOCATION                      EFX_CFG_LOCATION_INLINE
#define EFX_CFG_DEBOUNCESETPARAM_LOCATION                  EFX_CFG_LOCATION_INLINE
#define EFX_CFG_DIV_S64S32_S32_LOCATION                    EFX_CFG_LOCATION_FAST
#define EFX_CFG_DIV_S64S32_S64_LOCATION                    EFX_CFG_LOCATION_FAST
#define EFX_CFG_DIV_S64S32_U32_LOCATION                    EFX_CFG_LOCATION_FAST
#define EFX_CFG_DIV_S64U32_S32_LOCATION                    EFX_CFG_LOCATION_FAST
#define EFX_CFG_DIV_S64U32_S64_LOCATION                    EFX_CFG_LOCATION_FAST
#define EFX_CFG_DIV_S64U32_U32_LOCATION                    EFX_CFG_LOCATION_FAST
#define EFX_CFG_DT1TYP1CALC_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DT1TYP1OUT_S16_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DT1TYP1OUT_S8_LOCATION                     EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DT1TYP1SETSTATE_LOCATION                   EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DT1TYP2CALC_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DT1TYP2OUT_S16_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DT1TYP2OUT_S8_LOCATION                     EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_DT1TYP2SETSTATE_LOCATION                   EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_EDGEBIPOL_U8_U8_LOCATION                   EFX_CFG_LOCATION_INLINE
#define EFX_CFG_EDGEFALLING_U8_U8_LOCATION                 EFX_CFG_LOCATION_INLINE
#define EFX_CFG_EDGERISING_U8_U8_LOCATION                  EFX_CFG_LOCATION_INLINE
#define EFX_CFG_EXP_S32_S32_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_GT_S64S32_U8_LOCATION                      EFX_CFG_LOCATION_INLINE
#define EFX_CFG_GT_S64U32_U8_LOCATION                      EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HPFILTER_S16_S32_LOCATION                  EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_HPFILTER_S8_S16_LOCATION                   EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_HPFILTER_U16_S32_LOCATION                  EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_HPFILTER_U8_S16_LOCATION                   EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_HYPOT_U16U16_U16_LOCATION                  EFX_CFG_LOCATION_FAST
#define EFX_CFG_HYPOT_U32U32_U32_LOCATION                  EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_HYPOT_U8U8_U8_LOCATION                     EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_HYSTCENTERHALFDELTA_S16_U8_LOCATION        EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTCENTERHALFDELTA_S32_U8_LOCATION        EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTCENTERHALFDELTA_S8_U8_LOCATION         EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTCENTERHALFDELTA_U16_U8_LOCATION        EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTCENTERHALFDELTA_U32_U8_LOCATION        EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTCENTERHALFDELTA_U8_U8_LOCATION         EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTDELTARIGHT_S16_U8_LOCATION             EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTDELTARIGHT_S32_U8_LOCATION             EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTDELTARIGHT_S8_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTDELTARIGHT_U16_U8_LOCATION             EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTDELTARIGHT_U32_U8_LOCATION             EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTDELTARIGHT_U8_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTERESIS_S16_S16_LOCATION                EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTERESIS_S32_S32_LOCATION                EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTERESIS_S8_S8_LOCATION                  EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTERESIS_U16_U16_LOCATION                EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTERESIS_U32_U32_LOCATION                EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTERESIS_U8_U8_LOCATION                  EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTDELTA_S16_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTDELTA_S32_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTDELTA_S8_U8_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTDELTA_U16_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTDELTA_U32_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTDELTA_U8_U8_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTRIGHT_S16_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTRIGHT_S32_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTRIGHT_S8_U8_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTRIGHT_U16_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTRIGHT_U32_U8_LOCATION              EFX_CFG_LOCATION_INLINE
#define EFX_CFG_HYSTLEFTRIGHT_U8_U8_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_ICALC_LOCATION                             EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ILIMCALC_LOCATION                          EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_INTERVALCLOSED_S32_U8_LOCATION             EFX_CFG_LOCATION_INLINE
#define EFX_CFG_INTERVALCLOSED_U32_U8_LOCATION             EFX_CFG_LOCATION_INLINE
#define EFX_CFG_INTERVALLEFTOPEN_S32_U8_LOCATION           EFX_CFG_LOCATION_INLINE
#define EFX_CFG_INTERVALLEFTOPEN_U32_U8_LOCATION           EFX_CFG_LOCATION_INLINE
#define EFX_CFG_INTERVALOPEN_S32_U8_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_INTERVALOPEN_U32_U8_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_INTERVALRIGHTOPEN_S32_U8_LOCATION          EFX_CFG_LOCATION_INLINE
#define EFX_CFG_INTERVALRIGHTOPEN_U32_U8_LOCATION          EFX_CFG_LOCATION_INLINE
#define EFX_CFG_IOUT_S16_LOCATION                          EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_IOUT_S8_LOCATION                           EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_ISETSTATE_LOCATION                         EFX_CFG_LOCATION_INLINE
#define EFX_CFG_LPFILTER_S32_S32_LOCATION                  EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTER_U32_U32_LOCATION                  EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_S16S16S16_S16_LOCATION        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_S16S16U16_S16_LOCATION        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_S32S16U16_S32_LOCATION        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_S32S32U16_S32_LOCATION        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_U16U16S16_U16_LOCATION        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_U16U16U16_U16_LOCATION        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_U32U16U16_U32_LOCATION        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_U32U32U16_U32_LOCATION        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_U32U32U32_U32_LOCATION        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_LPFILTERFAC1_U8U8U8_U8_LOCATION            EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MEDIANSORT_S16_S16_LOCATION                EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MEDIANSORT_S32_S32_LOCATION                EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MEDIANSORT_S8_S8_LOCATION                  EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MEDIANSORT_U16_U16_LOCATION                EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MEDIANSORT_U32_U32_LOCATION                EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MEDIANSORT_U8_U8_LOCATION                  EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MOVINGAVERAGE_S16_S16_LOCATION             EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MOVINGAVERAGE_S32_S32_LOCATION             EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MUL_S64S32_S64_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MUL_S64S64_S64_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_MUL_S64U32_S64_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PCALC_LOCATION                             EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PDCALC_LOCATION                            EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PDOUT_S16_LOCATION                         EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PDOUT_S8_LOCATION                          EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PDSETPARAM_LOCATION                        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PDSETSTATE_LOCATION                        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIDOUT_S16_LOCATION                        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIDOUT_S8_LOCATION                         EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIDSETPARAM_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIDSETSTATE_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIDTYP1CALC_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIDTYP1LIMCALC_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIDTYP2CALC_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIDTYP2LIMCALC_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIOUT_S16_LOCATION                         EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PIOUT_S8_LOCATION                          EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PISETPARAM_LOCATION                        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PISETSTATE_LOCATION                        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PITYP1CALC_LOCATION                        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PITYP1LIMCALC_LOCATION                     EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PITYP2CALC_LOCATION                        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PITYP2LIMCALC_LOCATION                     EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_POUT_S16_LOCATION                          EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_POUT_S8_LOCATION                           EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PSETSTATE_LOCATION                         EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PT1CALC_LOCATION                           EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PT1OUT_S16_LOCATION                        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PT1OUT_S8_LOCATION                         EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_PT1SETSTATE_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_RAMPCALC_LOCATION                          EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_RAMPCALCJUMP_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_RAMPCALCSWITCH_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_RAMPCHECKACTIVITY_LOCATION                 EFX_CFG_LOCATION_INLINE
#define EFX_CFG_RAMPGETSWITCHPOS_LOCATION                  EFX_CFG_LOCATION_INLINE
#define EFX_CFG_RAMPINITSTATE_LOCATION                     EFX_CFG_LOCATION_INLINE
#define EFX_CFG_RAMPOUT_S32_LOCATION                       EFX_CFG_LOCATION_INLINE
#define EFX_CFG_RAMPSETPARAM_LOCATION                      EFX_CFG_LOCATION_INLINE
#define EFX_CFG_RSFLIPFLOP_LOCATION                        EFX_CFG_LOCATION_INLINE
#define EFX_CFG_SIN_S16_S16_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SIN_S32_S32_LOCATION                       EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SIN_S8_S8_LOCATION                         EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SLEWRATE_S16_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SLEWRATE_S32_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SLEWRATE_U16_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SLEWRATE_U32_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTASCEND_S16_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTASCEND_S32_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTASCEND_S8_LOCATION                     EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTASCEND_U16_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTASCEND_U32_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTASCEND_U8_LOCATION                     EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTDESCEND_S16_LOCATION                   EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTDESCEND_S32_LOCATION                   EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTDESCEND_S8_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTDESCEND_U16_LOCATION                   EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTDESCEND_U32_LOCATION                   EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SORTDESCEND_U8_LOCATION                    EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SQRT_U16_U16_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SQRT_U32_U32_LOCATION                      EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_SQRT_U8_U8_LOCATION                        EFX_CFG_LOCATION_NORMAL
#define EFX_CFG_TYPELIMITER_S32_S16_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_TYPELIMITER_S32_S8_LOCATION                EFX_CFG_LOCATION_INLINE
#define EFX_CFG_TYPELIMITER_S32_U16_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_TYPELIMITER_S32_U32_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_TYPELIMITER_S32_U8_LOCATION                EFX_CFG_LOCATION_INLINE
#define EFX_CFG_TYPELIMITER_U32_S16_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_TYPELIMITER_U32_S32_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_TYPELIMITER_U32_S8_LOCATION                EFX_CFG_LOCATION_INLINE
#define EFX_CFG_TYPELIMITER_U32_U16_LOCATION               EFX_CFG_LOCATION_INLINE
#define EFX_CFG_TYPELIMITER_U32_U8_LOCATION                EFX_CFG_LOCATION_INLINE

/*
 **********************************************************************************************************************
 * Implementation
 **********************************************************************************************************************
 */

/* Patch to speed up the run of QAC tool */
#if (!defined(__QACDF__) || (defined(__QACDF__) && defined(__SRVLIBS__)))

/* Normal code section ***********************************************************************************************/

#define EFX_START_SEC_CODE
#include "Efx_MemMap.h"
    extern Efx_sint64 Efx_Add_s64s32_s64(Efx_sint64 x_value, sint32 y_value);
    extern uint16 Efx_Arccos_s16_u16(sint16 x_value);
    extern uint32 Efx_Arccos_s32_u32(sint32 x_value);
    extern uint8 Efx_Arccos_s8_u8(sint8 x_value);
    extern sint16 Efx_Arcsin_s16_s16(sint16 x_value);
    extern sint32 Efx_Arcsin_s32_s32(sint32 x_value);
    extern sint8 Efx_Arcsin_s8_s8(sint8 x_value);
    extern sint16 Efx_Array_Average_s16_s16(sint16* Array, uint16 Count);
    extern sint32 Efx_Array_Average_s32_s32(sint32* Array, uint16 Count);
    extern sint32 Efx_CalcTeQ_s32(sint32 T1rec_s32, sint32 dT_s32);
    extern sint32 Efx_CalcTeQApp_s32(sint32 T1rec_s32, sint32 dT_s32);
    extern sint32 Efx_Cast_s64_s32(Efx_sint64 x_value);
    extern uint32 Efx_Cast_s64_u32(Efx_sint64 x_value);
    extern Efx_sint64 Efx_Cast_u32_s64(uint32 x_value);
    extern sint16 Efx_Cos_s16_s16(sint16 x_value);
    extern sint32 Efx_Cos_s32_s32(sint32 x_value);
    extern sint8 Efx_Cos_s8_s8(sint8 x_value);
    extern void Efx_CtrlSetLimits(Efx_Limits_Type* const Limit_cpst, sint32 Min_s32, sint32 Max_s32);
    extern sint16 Efx_DeadTime_s16_s16(sint16 X, sint32 DelayTime, sint32 StepTime, Efx_DeadTimeParam_Type* Param);
    extern uint8 Efx_Debounce_u8_u8(boolean X, Efx_DebounceState_Type* State, Efx_DebounceParam_Type* Param, sint32 dT);
    extern void Efx_DT1Typ1Calc(sint32 X_s32, Efx_StateDT1Typ1_Type* const State_cpst, sint32 K_s32, sint32 TeQ_s32, sint32 dT_s32);
    extern sint16 Efx_DT1Typ1Out_s16(const Efx_StateDT1Typ1_Type* const State_cpst);
    extern sint8 Efx_DT1Typ1Out_s8(const Efx_StateDT1Typ1_Type* const State_cpst);
    extern void Efx_DT1Typ1SetState(Efx_StateDT1Typ1_Type* const State_cpst, sint32 X1_s32, sint32 X2_s32, sint16 Y1_s16);
    extern void Efx_DT1Typ2Calc(sint32 X_s32, Efx_StateDT1Typ2_Type* const State_cpst, sint32 K_s32, sint32 TeQ_s32, sint32 dT_s32);
    extern sint16 Efx_DT1Typ2Out_s16(const Efx_StateDT1Typ2_Type* const State_cpst);
    extern sint8 Efx_DT1Typ2Out_s8(const Efx_StateDT1Typ2_Type* const State_cpst);
    extern void Efx_DT1Typ2SetState(Efx_StateDT1Typ2_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
    extern sint32 Efx_Exp_s32_s32(sint32 Value1);
    extern sint32 Efx_HpFilter_s16_s32(sint32 Yn1, sint16 Xn, sint16 Xn1, uint16 K);
    extern sint16 Efx_HpFilter_s8_s16(sint16 Yn1, sint8 Xn, sint8 Xn1, uint16 K);
    extern sint32 Efx_HpFilter_u16_s32(sint32 Yn1, uint16 Xn, uint16 Xn1, uint16 K);
    extern sint16 Efx_HpFilter_u8_s16(sint16 Yn1, uint8 Xn, uint8 Xn1, uint16 K);
    extern uint32 Efx_Hypot_u32u32_u32(uint32 x_value, uint32 y_value);
    extern uint8 Efx_Hypot_u8u8_u8(uint8 x_value, uint8 y_value);
    extern void Efx_ICalc(sint32 X_s32, Efx_StateI_Type* const State_cpst, sint32 K_s32, sint32 dT_s32);
    extern void Efx_ILimCalc(sint32 X_s32, Efx_StateI_Type* const State_cpst, sint32 K_s32, const Efx_Limits_Type* const Limit_cpst, sint32 dT_s32);
    extern sint16 Efx_IOut_s16(const Efx_StateI_Type* const State_cpst);
    extern sint8 Efx_IOut_s8(const Efx_StateI_Type* const State_cpst);
    extern sint32 Efx_LpFilter_s32_s32(sint32 input, sint32 old_output, uint32 tau_const, uint16 recurrence, uint8 reset, sint32 init_val, uint8* started);
    extern uint32 Efx_LpFilter_u32_u32(uint32 input, uint32 old_output, uint32 tau_const, uint16 recurrence, uint8 reset, uint32 init_val, uint8* started);
    extern sint16 Efx_LpFilterFac1_s16s16s16_s16(sint16 Yn1, sint16 Xn, sint16 fac);
    extern sint16 Efx_LpFilterFac1_s16s16u16_s16(sint16 Yn1, sint16 Xn, uint16 fac);
    extern sint32 Efx_LpFilterFac1_s32s16u16_s32(sint32 Yn1, sint16 Xn, uint16 fac);
    extern sint32 Efx_LpFilterFac1_s32s32u16_s32(sint32 Yn1, sint32 Xn, uint16 fac);
    extern uint16 Efx_LpFilterFac1_u16u16s16_u16(uint16 Yn1, uint16 Xn, sint16 fac);
    extern uint16 Efx_LpFilterFac1_u16u16u16_u16(uint16 Yn1, uint16 Xn, uint16 fac);
    extern uint32 Efx_LpFilterFac1_u32u16u16_u32(uint32 Yn1, uint16 Xn, uint16 fac);
    extern uint32 Efx_LpFilterFac1_u32u32u16_u32(uint32 Yn1, uint32 Xn, uint16 fac);
    extern uint32 Efx_LpFilterFac1_u32u32u32_u32(uint32 Yn1, uint32 Xn, uint32 fac);
    extern uint8 Efx_LpFilterFac1_u8u8u8_u8(uint8 Yn1, uint8 Xn, uint8 fac);
    extern sint16 Efx_MedianSort_s16_s16(sint16* const Array, uint8 Num);
    extern sint32 Efx_MedianSort_s32_s32(sint32* const Array, uint8 Num);
    extern sint8 Efx_MedianSort_s8_s8(sint8* const Array, uint8 Num);
    extern uint16 Efx_MedianSort_u16_u16(uint16* const Array, uint8 Num);
    extern uint32 Efx_MedianSort_u32_u32(uint32* const Array, uint8 Num);
    extern uint8 Efx_MedianSort_u8_u8(uint8* const Array, uint8 Num);
    extern sint16 Efx_MovingAverage_s16_s16(Efx_MovingAvrgS16_Type* const state, sint16 value);
    extern sint32 Efx_MovingAverage_s32_s32(Efx_MovingAvrgS32_Type* const state, sint32 value);
    extern Efx_sint64 Efx_Mul_s64s32_s64(Efx_sint64 x_value, sint32 y_value);
    extern Efx_sint64 Efx_Mul_s64s64_s64(Efx_sint64 x_value, Efx_sint64 y_value);
    extern Efx_sint64 Efx_Mul_s64u32_s64(Efx_sint64 x_value, uint32 y_value);
    extern void Efx_PCalc(sint32 X_s32, sint32* P_ps32, sint32 K_s32);
    extern void Efx_PDCalc(sint32 X_s32, Efx_StatePD_Type*const State_cpst, const Efx_ParamPD_Type* const Param_cpst, sint32 dT_s32);
    extern sint16 Efx_PDOut_s16(const Efx_StatePD_Type* const State_cpcst);
    extern sint8 Efx_PDOut_s8(const Efx_StatePD_Type* const State_cpcst);
    extern void Efx_PDSetParam(Efx_ParamPD_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32);
    extern void Efx_PDSetState(Efx_StatePD_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
    extern sint16 Efx_PIDOut_s16(const Efx_StatePID_Type* const State_cpst);
    extern sint8 Efx_PIDOut_s8(const Efx_StatePID_Type* const State_cpct);
    extern void Efx_PIDSetParam(Efx_ParamPID_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32, sint32 Tnrec_s32);
    extern void Efx_PIDSetState(Efx_StatePID_Type* const State_cpst, sint32 X1_s32, sint32 X2_s32, sint16 Y1_s16);
    extern void Efx_PIDTyp1Calc(sint32 X_s32, Efx_StatePID_Type* const State_cpst, const Efx_ParamPID_Type* const Param_cpst, sint32 dT_s32);
    extern void Efx_PIDTyp1LimCalc(sint32 X_s32, Efx_StatePID_Type* const State_cpst, const Efx_ParamPID_Type* const Param_cpst, const Efx_Limits_Type* const Limit_cpst, sint32 dT_s32);
    extern void Efx_PIDTyp2Calc(sint32 X_s32, Efx_StatePID_Type* const State_cpst, const Efx_ParamPID_Type* const Param_cpst, sint32 dT_s32);
    extern void Efx_PIDTyp2LimCalc(sint32 X_s32, Efx_StatePID_Type* const State_cpst, const Efx_ParamPID_Type* const Param_cpst, const Efx_Limits_Type* const Limit_cpst, sint32 dT_s32);
    extern sint16 Efx_PIOut_s16(const Efx_StatePI_Type* const State_cpst);
    extern sint8 Efx_PIOut_s8(const Efx_StatePI_Type* const State_cpst);
    extern void Efx_PISetParam(Efx_ParamPI_Type* const Param_cpst, sint32 K_s32, sint32 Tnrec);
    extern void Efx_PISetState(Efx_StatePI_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
    extern void Efx_PITyp1Calc(sint32 X_s32, Efx_StatePI_Type* const State_cpst, const Efx_ParamPI_Type* const Param_cpst, sint32 dT_s32);
    extern void Efx_PITyp1LimCalc(sint32 X_s32, Efx_StatePI_Type* const State_cpst, const Efx_ParamPI_Type* const Param_cpst, const Efx_Limits_Type* const Limit_cpst, sint32 dT_s32);
    extern void Efx_PITyp2Calc(sint32 X_s32, Efx_StatePI_Type* const State_cpst, const Efx_ParamPI_Type* const Param_cpst, sint32 dT_s32);
    extern void Efx_PITyp2LimCalc(sint32 X_s32, Efx_StatePI_Type*  State_cpst, const Efx_ParamPI_Type*  Param_cpst, const Efx_Limits_Type*  Limit_cpst, sint32 dT_s32);
    extern sint16 Efx_POut_s16(const sint32* const P_ps32);
    extern sint8 Efx_POut_s8(const sint32* const P_ps32);
    extern void Efx_PSetState(sint32* P_s32, sint16 Y_s16);
    extern void Efx_PT1Calc(sint32 X_s32, Efx_StatePT1_Type* const State_cpst, sint32 K_s32, sint32 TeQ_s32);
    extern sint16 Efx_PT1Out_s16(const Efx_StatePT1_Type* const State_cpst);
    extern sint8 Efx_PT1Out_s8(const Efx_StatePT1_Type* const State_cpst);
    extern void Efx_PT1SetState(Efx_StatePT1_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
    extern void Efx_RampCalc(sint32 X_s32, Efx_StateRamp_Type* const State_cpst, const Efx_ParamRamp_Type* const Param_cpcst, sint32 dT_s32);
    extern void Efx_RampCalcJump(sint32 X_s32, Efx_StateRamp_Type* const State_cpst);
    extern sint32 Efx_RampCalcSwitch(sint32 Xa_s32, sint32 Xb_s32, boolean Switch_B, Efx_StateRamp_Type* const State_cpst);
    extern sint16 Efx_Sin_s16_s16(sint16 x_value);
    extern sint32 Efx_Sin_s32_s32(sint32 x_value);
    extern sint8 Efx_Sin_s8_s8(sint8 x_value);
    extern void Efx_SlewRate_s16(uint16 limit_pos, sint16 input, uint16 limit_neg, sint16* output, uint8* init);
    extern void Efx_SlewRate_s32(uint32 limit_pos, sint32 input, uint32 limit_neg, sint32* output, uint8* init);
    extern void Efx_SlewRate_u16(uint16 limit_pos, uint16 input, uint16 limit_neg, uint16* output, uint8* init);
    extern void Efx_SlewRate_u32(uint32 limit_pos, uint32 input, uint32 limit_neg, uint32* output, uint8* init);
    extern void Efx_SortAscend_s16(sint16* Array, uint16 Num);
    extern void Efx_SortAscend_s32(sint32* Array, uint16 Num);
    extern void Efx_SortAscend_s8(sint8* Array, uint16 Num);
    extern void Efx_SortAscend_u16(uint16* Array, uint16 Num);
    extern void Efx_SortAscend_u32(uint32* Array, uint16 Num);
    extern void Efx_SortAscend_u8(uint8* Array, uint16 Num);
    extern void Efx_SortDescend_s16(sint16* Array, uint16 Num);
    extern void Efx_SortDescend_s32(sint32* Array, uint16 Num);
    extern void Efx_SortDescend_s8(sint8* Array, uint16 Num);
    extern void Efx_SortDescend_u16(uint16* Array, uint16 Num);
    extern void Efx_SortDescend_u32(uint32* Array, uint16 Num);
    extern void Efx_SortDescend_u8(uint8* Array, uint16 Num);
    extern uint16 Efx_Sqrt_u16_u16(uint16 x_value);
    extern uint32 Efx_Sqrt_u32_u32(uint32 x_value);
    extern uint8 Efx_Sqrt_u8_u8(uint8 x_value);
#define EFX_STOP_SEC_CODE
#include "Efx_MemMap.h"


/* Fast code section *************************************************************************************************/

#define EFX_START_SEC_CODE_FAST
#include "Efx_MemMap.h"
    extern Efx_sint64 Efx_Add_s64s64_s64(Efx_sint64 x_value, Efx_sint64 y_value);
    extern Efx_sint64 Efx_Add_s64u32_s64(Efx_sint64 x_value, uint32 y_value);
    extern sint32 Efx_Div_s64s32_s32(Efx_sint64 x_value, sint32 y_value);
    extern Efx_sint64 Efx_Div_s64s32_s64(Efx_sint64 x_value, sint32 y_value);
    extern uint32 Efx_Div_s64s32_u32(Efx_sint64 x_value, sint32 y_value);
    extern sint32 Efx_Div_s64u32_s32(Efx_sint64 x_value, uint32 y_value);
    extern Efx_sint64 Efx_Div_s64u32_s64(Efx_sint64 x_value, uint32 y_value);
    extern uint32 Efx_Div_s64u32_u32(Efx_sint64 x_value, uint32 y_value);
    extern uint16 Efx_Hypot_u16u16_u16(uint16 x_value, uint16 y_value);
#define EFX_STOP_SEC_CODE_FAST
#include "Efx_MemMap.h"


/* Inlining **********************************************************************************************************/

#define Efx_Average_s32_s32                      rba_EfxTCCommon_Prv_Average_s32_s32_Inl
#define Efx_Counter_u16_u16                      rba_EfxTCCommon_Prv_Counter_u16_u16_Inl
#define Efx_Counter_u32_u32                      rba_EfxTCCommon_Prv_Counter_u32_u32_Inl
#define Efx_Counter_u8_u8                        rba_EfxTCCommon_Prv_Counter_u8_u8_Inl
#define Efx_CounterSet_u16                       Efx_Prv_CounterSet_u16_Inl
#define Efx_CounterSet_u32                       Efx_Prv_CounterSet_u32_Inl
#define Efx_CounterSet_u8                        Efx_Prv_CounterSet_u8_Inl
#define Efx_DebounceInit                         Efx_Prv_DebounceInit_Inl
#define Efx_DebounceSetParam                     Efx_Prv_DebounceSetParam_Inl
#define Efx_EdgeBipol_u8_u8                      Efx_Prv_EdgeBipol_u8_u8_Inl
#define Efx_EdgeFalling_u8_u8                    Efx_Prv_EdgeFalling_u8_u8_Inl
#define Efx_EdgeRising_u8_u8                     Efx_Prv_EdgeRising_u8_u8_Inl
#define Efx_Gt_s64s32_u8                         Efx_Prv_Gt_s64s32_u8_Inl
#define Efx_Gt_s64u32_u8                         Efx_Prv_Gt_s64u32_u8_Inl
#define Efx_HystCenterHalfDelta_s16_u8           Efx_Prv_HystCenterHalfDelta_s16_u8_Inl
#define Efx_HystCenterHalfDelta_s32_u8           rba_EfxTCCommon_Prv_HystCenterHalfDelta_s32_u8_Inl
#define Efx_HystCenterHalfDelta_s8_u8            Efx_Prv_HystCenterHalfDelta_s8_u8_Inl
#define Efx_HystCenterHalfDelta_u16_u8           Efx_Prv_HystCenterHalfDelta_u16_u8_Inl
#define Efx_HystCenterHalfDelta_u32_u8           rba_EfxTCCommon_Prv_HystCenterHalfDelta_u32_u8_Inl
#define Efx_HystCenterHalfDelta_u8_u8            Efx_Prv_HystCenterHalfDelta_u8_u8_Inl
#define Efx_HystDeltaRight_s16_u8                Efx_Prv_HystDeltaRight_s16_u8_Inl
#define Efx_HystDeltaRight_s32_u8                rba_EfxTCCommon_Prv_HystDeltaRight_s32_u8_Inl
#define Efx_HystDeltaRight_s8_u8                 Efx_Prv_HystDeltaRight_s8_u8_Inl
#define Efx_HystDeltaRight_u16_u8                Efx_Prv_HystDeltaRight_u16_u8_Inl
#define Efx_HystDeltaRight_u32_u8                rba_EfxTCCommon_Prv_HystDeltaRight_u32_u8_Inl
#define Efx_HystDeltaRight_u8_u8                 Efx_Prv_HystDeltaRight_u8_u8_Inl
#define Efx_Hysteresis_s16_s16                   Efx_Prv_Hysteresis_s16_s16_Inl
#define Efx_Hysteresis_s32_s32                   Efx_Prv_Hysteresis_s32_s32_Inl
#define Efx_Hysteresis_s8_s8                     Efx_Prv_Hysteresis_s8_s8_Inl
#define Efx_Hysteresis_u16_u16                   Efx_Prv_Hysteresis_u16_u16_Inl
#define Efx_Hysteresis_u32_u32                   Efx_Prv_Hysteresis_u32_u32_Inl
#define Efx_Hysteresis_u8_u8                     Efx_Prv_Hysteresis_u8_u8_Inl
#define Efx_HystLeftDelta_s16_u8                 Efx_Prv_HystLeftDelta_s16_u8_Inl
#define Efx_HystLeftDelta_s32_u8                 rba_EfxTCCommon_Prv_HystLeftDelta_s32_u8_Inl
#define Efx_HystLeftDelta_s8_u8                  Efx_Prv_HystLeftDelta_s8_u8_Inl
#define Efx_HystLeftDelta_u16_u8                 Efx_Prv_HystLeftDelta_u16_u8_Inl
#define Efx_HystLeftDelta_u32_u8                 rba_EfxTCCommon_Prv_HystLeftDelta_u32_u8_Inl
#define Efx_HystLeftDelta_u8_u8                  Efx_Prv_HystLeftDelta_u8_u8_Inl
#define Efx_HystLeftRight_s16_u8                 Efx_Prv_HystLeftRight_s16_u8_Inl
#define Efx_HystLeftRight_s32_u8                 Efx_Prv_HystLeftRight_s32_u8_Inl
#define Efx_HystLeftRight_s8_u8                  Efx_Prv_HystLeftRight_s8_u8_Inl
#define Efx_HystLeftRight_u16_u8                 Efx_Prv_HystLeftRight_u16_u8_Inl
#define Efx_HystLeftRight_u32_u8                 Efx_Prv_HystLeftRight_u32_u8_Inl
#define Efx_HystLeftRight_u8_u8                  Efx_Prv_HystLeftRight_u8_u8_Inl
#define Efx_IntervalClosed_s32_u8                Efx_Prv_IntervalClosed_s32_u8_Inl
#define Efx_IntervalClosed_u32_u8                Efx_Prv_IntervalClosed_u32_u8_Inl
#define Efx_IntervalLeftOpen_s32_u8              Efx_Prv_IntervalLeftOpen_s32_u8_Inl
#define Efx_IntervalLeftOpen_u32_u8              Efx_Prv_IntervalLeftOpen_u32_u8_Inl
#define Efx_IntervalOpen_s32_u8                  Efx_Prv_IntervalOpen_s32_u8_Inl
#define Efx_IntervalOpen_u32_u8                  Efx_Prv_IntervalOpen_u32_u8_Inl
#define Efx_IntervalRightOpen_s32_u8             Efx_Prv_IntervalRightOpen_s32_u8_Inl
#define Efx_IntervalRightOpen_u32_u8             Efx_Prv_IntervalRightOpen_u32_u8_Inl
#define Efx_ISetState                            Efx_Prv_ISetState_Inl
#define Efx_RampCheckActivity                    Efx_Prv_RampCheckActivity_Inl
#define Efx_RampGetSwitchPos                     Efx_Prv_RampGetSwitchPos_Inl
#define Efx_RampInitState                        Efx_Prv_RampInitState_Inl
#define Efx_RampOut_s32                          Efx_Prv_RampOut_s32_Inl
#define Efx_RampSetParam                         Efx_Prv_RampSetParam_Inl
#define Efx_RSFlipFlop                           Efx_Prv_RSFlipFlop_Inl
#define Efx_TypeLimiter_s32_s16                  rba_EfxTCCommon_Prv_TypeLimiter_s32_s16_Inl
#define Efx_TypeLimiter_s32_s8                   rba_EfxTCCommon_Prv_TypeLimiter_s32_s8_Inl
#define Efx_TypeLimiter_s32_u16                  rba_EfxTCCommon_Prv_TypeLimiter_s32_u16_Inl
#define Efx_TypeLimiter_s32_u32                  rba_EfxTCCommon_Prv_TypeLimiter_s32_u32_Inl
#define Efx_TypeLimiter_s32_u8                   rba_EfxTCCommon_Prv_TypeLimiter_s32_u8_Inl
#define Efx_TypeLimiter_u32_s16                  rba_EfxTCCommon_Prv_TypeLimiter_u32_s16_Inl
#define Efx_TypeLimiter_u32_s32                  rba_EfxTCCommon_Prv_TypeLimiter_u32_s32_Inl
#define Efx_TypeLimiter_u32_s8                   rba_EfxTCCommon_Prv_TypeLimiter_u32_s8_Inl
#define Efx_TypeLimiter_u32_u16                  rba_EfxTCCommon_Prv_TypeLimiter_u32_u16_Inl
#define Efx_TypeLimiter_u32_u8                   rba_EfxTCCommon_Prv_TypeLimiter_u32_u8_Inl

#else
    extern Efx_sint64 Efx_Add_s64s32_s64(Efx_sint64 x_value, sint32 y_value);
    extern Efx_sint64 Efx_Add_s64s64_s64(Efx_sint64 x_value, Efx_sint64 y_value);
    extern Efx_sint64 Efx_Add_s64u32_s64(Efx_sint64 x_value, uint32 y_value);
    extern uint16 Efx_Arccos_s16_u16(sint16 x_value);
    extern uint32 Efx_Arccos_s32_u32(sint32 x_value);
    extern uint8 Efx_Arccos_s8_u8(sint8 x_value);
    extern sint16 Efx_Arcsin_s16_s16(sint16 x_value);
    extern sint32 Efx_Arcsin_s32_s32(sint32 x_value);
    extern sint8 Efx_Arcsin_s8_s8(sint8 x_value);
    extern sint16 Efx_Array_Average_s16_s16(sint16* Array, uint16 Count);
    extern sint32 Efx_Array_Average_s32_s32(sint32* Array, uint16 Count);
    extern sint32 Efx_Average_s32_s32(sint32 value1, sint32 value2);
    extern sint32 Efx_CalcTeQ_s32(sint32 T1rec_s32, sint32 dT_s32);
    extern sint32 Efx_CalcTeQApp_s32(sint32 T1rec_s32, sint32 dT_s32);
    extern sint32 Efx_Cast_s64_s32(Efx_sint64 x_value);
    extern uint32 Efx_Cast_s64_u32(Efx_sint64 x_value);
    extern Efx_sint64 Efx_Cast_u32_s64(uint32 x_value);
    extern sint16 Efx_Cos_s16_s16(sint16 x_value);
    extern sint32 Efx_Cos_s32_s32(sint32 x_value);
    extern sint8 Efx_Cos_s8_s8(sint8 x_value);
    extern uint16 Efx_Counter_u16_u16(uint16* CounterVal);
    extern uint32 Efx_Counter_u32_u32(uint32* CounterVal);
    extern uint8 Efx_Counter_u8_u8(uint8* CounterVal);
    extern void Efx_CounterSet_u16(uint16* const CounterVal, uint16 Val);
    extern void Efx_CounterSet_u32(uint32* const CounterVal, uint32 Val);
    extern void Efx_CounterSet_u8(uint8* const CounterVal, uint8 Val);
    extern void Efx_CtrlSetLimits(Efx_Limits_Type* const Limit_cpst, sint32 Min_s32, sint32 Max_s32);
    extern sint16 Efx_DeadTime_s16_s16(sint16 X, sint32 DelayTime, sint32 StepTime, Efx_DeadTimeParam_Type* Param);
    extern uint8 Efx_Debounce_u8_u8(boolean X, Efx_DebounceState_Type* State, Efx_DebounceParam_Type* Param, sint32 dT);
    extern void Efx_DebounceInit(Efx_DebounceState_Type* State, boolean X);
    extern void Efx_DebounceSetParam(Efx_DebounceParam_Type* Param, sint32 TimeHighLow, sint32 TimeLowHigh);
    extern sint32 Efx_Div_s64s32_s32(Efx_sint64 x_value, sint32 y_value);
    extern Efx_sint64 Efx_Div_s64s32_s64(Efx_sint64 x_value, sint32 y_value);
    extern uint32 Efx_Div_s64s32_u32(Efx_sint64 x_value, sint32 y_value);
    extern sint32 Efx_Div_s64u32_s32(Efx_sint64 x_value, uint32 y_value);
    extern Efx_sint64 Efx_Div_s64u32_s64(Efx_sint64 x_value, uint32 y_value);
    extern uint32 Efx_Div_s64u32_u32(Efx_sint64 x_value, uint32 y_value);
    extern void Efx_DT1Typ1Calc(sint32 X_s32, Efx_StateDT1Typ1_Type* const State_cpst, sint32 K_s32, sint32 TeQ_s32, sint32 dT_s32);
    extern sint16 Efx_DT1Typ1Out_s16(const Efx_StateDT1Typ1_Type* const State_cpst);
    extern sint8 Efx_DT1Typ1Out_s8(const Efx_StateDT1Typ1_Type* const State_cpst);
    extern void Efx_DT1Typ1SetState(Efx_StateDT1Typ1_Type* const State_cpst, sint32 X1_s32, sint32 X2_s32, sint16 Y1_s16);
    extern void Efx_DT1Typ2Calc(sint32 X_s32, Efx_StateDT1Typ2_Type* const State_cpst, sint32 K_s32, sint32 TeQ_s32, sint32 dT_s32);
    extern sint16 Efx_DT1Typ2Out_s16(const Efx_StateDT1Typ2_Type* const State_cpst);
    extern sint8 Efx_DT1Typ2Out_s8(const Efx_StateDT1Typ2_Type* const State_cpst);
    extern void Efx_DT1Typ2SetState(Efx_StateDT1Typ2_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
    extern boolean Efx_EdgeBipol_u8_u8(boolean Inp_Val, boolean* Old_Val);
    extern boolean Efx_EdgeFalling_u8_u8(boolean Inp_Val, boolean* Old_Val);
    extern boolean Efx_EdgeRising_u8_u8(boolean Inp_Val, boolean* Old_Val);
    extern sint32 Efx_Exp_s32_s32(sint32 Value1);
    extern boolean Efx_Gt_s64s32_u8(Efx_sint64 x_value, sint32 y_value);
    extern boolean Efx_Gt_s64u32_u8(Efx_sint64 x_value, uint32 y_value);
    extern sint32 Efx_HpFilter_s16_s32(sint32 Yn1, sint16 Xn, sint16 Xn1, uint16 K);
    extern sint16 Efx_HpFilter_s8_s16(sint16 Yn1, sint8 Xn, sint8 Xn1, uint16 K);
    extern sint32 Efx_HpFilter_u16_s32(sint32 Yn1, uint16 Xn, uint16 Xn1, uint16 K);
    extern sint16 Efx_HpFilter_u8_s16(sint16 Yn1, uint8 Xn, uint8 Xn1, uint16 K);
    extern uint16 Efx_Hypot_u16u16_u16(uint16 x_value, uint16 y_value);
    extern uint32 Efx_Hypot_u32u32_u32(uint32 x_value, uint32 y_value);
    extern uint8 Efx_Hypot_u8u8_u8(uint8 x_value, uint8 y_value);
    extern boolean Efx_HystCenterHalfDelta_s16_u8(sint16 X, sint16 center, sint16 halfDelta, boolean* State);
    extern boolean Efx_HystCenterHalfDelta_s32_u8(sint32 X, sint32 center, sint32 halfDelta, boolean* State);
    extern boolean Efx_HystCenterHalfDelta_s8_u8(sint8 X, sint8 center, sint8 halfDelta, boolean* State);
    extern boolean Efx_HystCenterHalfDelta_u16_u8(uint16 X, uint16 center, uint16 halfDelta, boolean* State);
    extern boolean Efx_HystCenterHalfDelta_u32_u8(uint32 X, uint32 center, uint32 halfDelta, boolean* State);
    extern boolean Efx_HystCenterHalfDelta_u8_u8(uint8 X, uint8 center, uint8 halfDelta, boolean* State);
    extern boolean Efx_HystDeltaRight_s16_u8(sint16 X, sint16 Delta, sint16 Rsp, boolean* State);
    extern boolean Efx_HystDeltaRight_s32_u8(sint32 X, sint32 Delta, sint32 Rsp, boolean* State);
    extern boolean Efx_HystDeltaRight_s8_u8(sint8 X, sint8 Delta, sint8 Rsp, boolean* State);
    extern boolean Efx_HystDeltaRight_u16_u8(uint16 X, uint16 Delta, uint16 Rsp, boolean* State);
    extern boolean Efx_HystDeltaRight_u32_u8(uint32 X, uint32 Delta, uint32 Rsp, boolean* State);
    extern boolean Efx_HystDeltaRight_u8_u8(uint8 X, uint8 Delta, uint8 Rsp, boolean* State);
    extern sint16 Efx_Hysteresis_s16_s16(sint16 input, sint16 thresholdLow, sint16 thresholdHigh, sint16 Out_Val, sint16 Out_LowThresholdVal, sint16 Out_HighThresholdVal);
    extern sint32 Efx_Hysteresis_s32_s32(sint32 input, sint32 thresholdLow, sint32 thresholdHigh, sint32 Out_Val, sint32 Out_LowThresholdVal, sint32 Out_HighThresholdVal);
    extern sint8 Efx_Hysteresis_s8_s8(sint8 input, sint8 thresholdLow, sint8 thresholdHigh, sint8 Out_Val, sint8 Out_LowThresholdVal, sint8 Out_HighThresholdVal);
    extern uint16 Efx_Hysteresis_u16_u16(uint16 input, uint16 thresholdLow, uint16 thresholdHigh, uint16 Out_Val, uint16 Out_LowThresholdVal, uint16 Out_HighThresholdVal);
    extern uint32 Efx_Hysteresis_u32_u32(uint32 input, uint32 thresholdLow, uint32 thresholdHigh, uint32 Out_Val, uint32 Out_LowThresholdVal, uint32 Out_HighThresholdVal);
    extern uint8 Efx_Hysteresis_u8_u8(uint8 input, uint8 thresholdLow, uint8 thresholdHigh, uint8 Out_Val, uint8 Out_LowThresholdVal, uint8 Out_HighThresholdVal);
    extern boolean Efx_HystLeftDelta_s16_u8(sint16 X, sint16 Lsp, sint16 Delta, boolean* State);
    extern boolean Efx_HystLeftDelta_s32_u8(sint32 X, sint32 Lsp, sint32 Delta, boolean* State);
    extern boolean Efx_HystLeftDelta_s8_u8(sint8 X, sint8 Lsp, sint8 Delta, boolean* State);
    extern boolean Efx_HystLeftDelta_u16_u8(uint16 X, uint16 Lsp, uint16 Delta, boolean* State);
    extern boolean Efx_HystLeftDelta_u32_u8(uint32 X, uint32 Lsp, uint32 Delta, boolean* State);
    extern boolean Efx_HystLeftDelta_u8_u8(uint8 X, uint8 Lsp, uint8 Delta, boolean* State);
    extern boolean Efx_HystLeftRight_s16_u8(sint16 X, sint16 Lsp, sint16 Rsp, boolean* State);
    extern boolean Efx_HystLeftRight_s32_u8(sint32 X, sint32 Lsp, sint32 Rsp, boolean* State);
    extern boolean Efx_HystLeftRight_s8_u8(sint8 X, sint8 Lsp, sint8 Rsp, boolean* State);
    extern boolean Efx_HystLeftRight_u16_u8(uint16 X, uint16 Lsp, uint16 Rsp, boolean* State);
    extern boolean Efx_HystLeftRight_u32_u8(uint32 X, uint32 Lsp, uint32 Rsp, boolean* State);
    extern boolean Efx_HystLeftRight_u8_u8(uint8 X, uint8 Lsp, uint8 Rsp, boolean* State);
    extern void Efx_ICalc(sint32 X_s32, Efx_StateI_Type* const State_cpst, sint32 K_s32, sint32 dT_s32);
    extern void Efx_ILimCalc(sint32 X_s32, Efx_StateI_Type* const State_cpst, sint32 K_s32, const Efx_Limits_Type* const Limit_cpst, sint32 dT_s32);
    extern boolean Efx_IntervalClosed_s32_u8(sint32 MinVal, sint32 InpVal, sint32 MaxVal);
    extern boolean Efx_IntervalClosed_u32_u8(uint32 MinVal, uint32 InpVal, uint32 MaxVal);
    extern boolean Efx_IntervalLeftOpen_s32_u8(sint32 MinVal, sint32 InpVal, sint32 MaxVal);
    extern boolean Efx_IntervalLeftOpen_u32_u8(uint32 MinVal, uint32 InpVal, uint32 MaxVal);
    extern boolean Efx_IntervalOpen_s32_u8(sint32 MinVal, sint32 InpVal, sint32 MaxVal);
    extern boolean Efx_IntervalOpen_u32_u8(uint32 MinVal, uint32 InpVal, uint32 MaxVal);
    extern boolean Efx_IntervalRightOpen_s32_u8(sint32 MinVal, sint32 InpVal, sint32 MaxVal);
    extern boolean Efx_IntervalRightOpen_u32_u8(uint32 MinVal, uint32 InpVal, uint32 MaxVal);
    extern sint16 Efx_IOut_s16(const Efx_StateI_Type* const State_cpst);
    extern sint8 Efx_IOut_s8(const Efx_StateI_Type* const State_cpst);
    extern void Efx_ISetState(Efx_StateI_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
    extern sint32 Efx_LpFilter_s32_s32(sint32 input, sint32 old_output, uint32 tau_const, uint16 recurrence, uint8 reset, sint32 init_val, uint8* started);
    extern uint32 Efx_LpFilter_u32_u32(uint32 input, uint32 old_output, uint32 tau_const, uint16 recurrence, uint8 reset, uint32 init_val, uint8* started);
    extern sint16 Efx_LpFilterFac1_s16s16s16_s16(sint16 Yn1, sint16 Xn, sint16 fac);
    extern sint16 Efx_LpFilterFac1_s16s16u16_s16(sint16 Yn1, sint16 Xn, uint16 fac);
    extern sint32 Efx_LpFilterFac1_s32s16u16_s32(sint32 Yn1, sint16 Xn, uint16 fac);
    extern sint32 Efx_LpFilterFac1_s32s32u16_s32(sint32 Yn1, sint32 Xn, uint16 fac);
    extern uint16 Efx_LpFilterFac1_u16u16s16_u16(uint16 Yn1, uint16 Xn, sint16 fac);
    extern uint16 Efx_LpFilterFac1_u16u16u16_u16(uint16 Yn1, uint16 Xn, uint16 fac);
    extern uint32 Efx_LpFilterFac1_u32u16u16_u32(uint32 Yn1, uint16 Xn, uint16 fac);
    extern uint32 Efx_LpFilterFac1_u32u32u16_u32(uint32 Yn1, uint32 Xn, uint16 fac);
    extern uint32 Efx_LpFilterFac1_u32u32u32_u32(uint32 Yn1, uint32 Xn, uint32 fac);
    extern uint8 Efx_LpFilterFac1_u8u8u8_u8(uint8 Yn1, uint8 Xn, uint8 fac);
    extern sint16 Efx_MedianSort_s16_s16(sint16* const Array, uint8 Num);
    extern sint32 Efx_MedianSort_s32_s32(sint32* const Array, uint8 Num);
    extern sint8 Efx_MedianSort_s8_s8(sint8* const Array, uint8 Num);
    extern uint16 Efx_MedianSort_u16_u16(uint16* const Array, uint8 Num);
    extern uint32 Efx_MedianSort_u32_u32(uint32* const Array, uint8 Num);
    extern uint8 Efx_MedianSort_u8_u8(uint8* const Array, uint8 Num);
    extern sint16 Efx_MovingAverage_s16_s16(Efx_MovingAvrgS16_Type* const state, sint16 value);
    extern sint32 Efx_MovingAverage_s32_s32(Efx_MovingAvrgS32_Type* const state, sint32 value);
    extern Efx_sint64 Efx_Mul_s64s32_s64(Efx_sint64 x_value, sint32 y_value);
    extern Efx_sint64 Efx_Mul_s64s64_s64(Efx_sint64 x_value, Efx_sint64 y_value);
    extern Efx_sint64 Efx_Mul_s64u32_s64(Efx_sint64 x_value, uint32 y_value);
    extern void Efx_PCalc(sint32 X_s32, sint32* P_ps32, sint32 K_s32);
    extern void Efx_PDCalc(sint32 X_s32, Efx_StatePD_Type*const State_cpst, const Efx_ParamPD_Type* const Param_cpst, sint32 dT_s32);
    extern sint16 Efx_PDOut_s16(const Efx_StatePD_Type* const State_cpcst);
    extern sint8 Efx_PDOut_s8(const Efx_StatePD_Type* const State_cpcst);
    extern void Efx_PDSetParam(Efx_ParamPD_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32);
    extern void Efx_PDSetState(Efx_StatePD_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
    extern sint16 Efx_PIDOut_s16(const Efx_StatePID_Type* const State_cpst);
    extern sint8 Efx_PIDOut_s8(const Efx_StatePID_Type* const State_cpct);
    extern void Efx_PIDSetParam(Efx_ParamPID_Type* const Param_cpst, sint32 K_s32, sint32 Tv_s32, sint32 Tnrec_s32);
    extern void Efx_PIDSetState(Efx_StatePID_Type* const State_cpst, sint32 X1_s32, sint32 X2_s32, sint16 Y1_s16);
    extern void Efx_PIDTyp1Calc(sint32 X_s32, Efx_StatePID_Type* const State_cpst, const Efx_ParamPID_Type* const Param_cpst, sint32 dT_s32);
    extern void Efx_PIDTyp1LimCalc(sint32 X_s32, Efx_StatePID_Type* const State_cpst, const Efx_ParamPID_Type* const Param_cpst, const Efx_Limits_Type* const Limit_cpst, sint32 dT_s32);
    extern void Efx_PIDTyp2Calc(sint32 X_s32, Efx_StatePID_Type* const State_cpst, const Efx_ParamPID_Type* const Param_cpst, sint32 dT_s32);
    extern void Efx_PIDTyp2LimCalc(sint32 X_s32, Efx_StatePID_Type* const State_cpst, const Efx_ParamPID_Type* const Param_cpst, const Efx_Limits_Type* const Limit_cpst, sint32 dT_s32);
    extern sint16 Efx_PIOut_s16(const Efx_StatePI_Type* const State_cpst);
    extern sint8 Efx_PIOut_s8(const Efx_StatePI_Type* const State_cpst);
    extern void Efx_PISetParam(Efx_ParamPI_Type* const Param_cpst, sint32 K_s32, sint32 Tnrec);
    extern void Efx_PISetState(Efx_StatePI_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
    extern void Efx_PITyp1Calc(sint32 X_s32, Efx_StatePI_Type* const State_cpst, const Efx_ParamPI_Type* const Param_cpst, sint32 dT_s32);
    extern void Efx_PITyp1LimCalc(sint32 X_s32, Efx_StatePI_Type* const State_cpst, const Efx_ParamPI_Type* const Param_cpst, const Efx_Limits_Type* const Limit_cpst, sint32 dT_s32);
    extern void Efx_PITyp2Calc(sint32 X_s32, Efx_StatePI_Type* const State_cpst, const Efx_ParamPI_Type* const Param_cpst, sint32 dT_s32);
    extern void Efx_PITyp2LimCalc(sint32 X_s32, Efx_StatePI_Type*  State_cpst, const Efx_ParamPI_Type*  Param_cpst, const Efx_Limits_Type*  Limit_cpst, sint32 dT_s32);
    extern sint16 Efx_POut_s16(const sint32* const P_ps32);
    extern sint8 Efx_POut_s8(const sint32* const P_ps32);
    extern void Efx_PSetState(sint32* P_s32, sint16 Y_s16);
    extern void Efx_PT1Calc(sint32 X_s32, Efx_StatePT1_Type* const State_cpst, sint32 K_s32, sint32 TeQ_s32);
    extern sint16 Efx_PT1Out_s16(const Efx_StatePT1_Type* const State_cpst);
    extern sint8 Efx_PT1Out_s8(const Efx_StatePT1_Type* const State_cpst);
    extern void Efx_PT1SetState(Efx_StatePT1_Type* const State_cpst, sint32 X1_s32, sint16 Y1_s16);
    extern void Efx_RampCalc(sint32 X_s32, Efx_StateRamp_Type* const State_cpst, const Efx_ParamRamp_Type* const Param_cpcst, sint32 dT_s32);
    extern void Efx_RampCalcJump(sint32 X_s32, Efx_StateRamp_Type* const State_cpst);
    extern sint32 Efx_RampCalcSwitch(sint32 Xa_s32, sint32 Xb_s32, boolean Switch_B, Efx_StateRamp_Type* const State_cpst);
    extern boolean Efx_RampCheckActivity(Efx_StateRamp_Type* const State_cpst);
    extern boolean Efx_RampGetSwitchPos(Efx_StateRamp_Type* const State_cpst);
    extern void Efx_RampInitState(Efx_StateRamp_Type* const State_cpst, sint32 Val_s32);
    extern sint32 Efx_RampOut_s32(const Efx_StateRamp_Type* const State_cpcst);
    extern void Efx_RampSetParam(Efx_ParamRamp_Type* const Param_cpst, uint32 SlopePosVal_u32, uint32 SlopeNegVal_u32);
    extern boolean Efx_RSFlipFlop(boolean R_Val, boolean S_Val, boolean* State_Val);
    extern sint16 Efx_Sin_s16_s16(sint16 x_value);
    extern sint32 Efx_Sin_s32_s32(sint32 x_value);
    extern sint8 Efx_Sin_s8_s8(sint8 x_value);
    extern void Efx_SlewRate_s16(uint16 limit_pos, sint16 input, uint16 limit_neg, sint16* output, uint8* init);
    extern void Efx_SlewRate_s32(uint32 limit_pos, sint32 input, uint32 limit_neg, sint32* output, uint8* init);
    extern void Efx_SlewRate_u16(uint16 limit_pos, uint16 input, uint16 limit_neg, uint16* output, uint8* init);
    extern void Efx_SlewRate_u32(uint32 limit_pos, uint32 input, uint32 limit_neg, uint32* output, uint8* init);
    extern void Efx_SortAscend_s16(sint16* Array, uint16 Num);
    extern void Efx_SortAscend_s32(sint32* Array, uint16 Num);
    extern void Efx_SortAscend_s8(sint8* Array, uint16 Num);
    extern void Efx_SortAscend_u16(uint16* Array, uint16 Num);
    extern void Efx_SortAscend_u32(uint32* Array, uint16 Num);
    extern void Efx_SortAscend_u8(uint8* Array, uint16 Num);
    extern void Efx_SortDescend_s16(sint16* Array, uint16 Num);
    extern void Efx_SortDescend_s32(sint32* Array, uint16 Num);
    extern void Efx_SortDescend_s8(sint8* Array, uint16 Num);
    extern void Efx_SortDescend_u16(uint16* Array, uint16 Num);
    extern void Efx_SortDescend_u32(uint32* Array, uint16 Num);
    extern void Efx_SortDescend_u8(uint8* Array, uint16 Num);
    extern uint16 Efx_Sqrt_u16_u16(uint16 x_value);
    extern uint32 Efx_Sqrt_u32_u32(uint32 x_value);
    extern uint8 Efx_Sqrt_u8_u8(uint8 x_value);
    extern sint16 Efx_TypeLimiter_s32_s16(sint32 Input_Val);
    extern sint8 Efx_TypeLimiter_s32_s8(sint32 Input_Val);
    extern uint16 Efx_TypeLimiter_s32_u16(sint32 Input_Val);
    extern uint32 Efx_TypeLimiter_s32_u32(sint32 Input_Val);
    extern uint8 Efx_TypeLimiter_s32_u8(sint32 Input_Val);
    extern sint16 Efx_TypeLimiter_u32_s16(uint32 Input_Val);
    extern sint32 Efx_TypeLimiter_u32_s32(uint32 Input_Val);
    extern sint8 Efx_TypeLimiter_u32_s8(uint32 Input_Val);
    extern uint16 Efx_TypeLimiter_u32_u16(uint32 Input_Val);
    extern uint8 Efx_TypeLimiter_u32_u8(uint32 Input_Val);
#endif
/* EFX_CFG_H_ */
#endif
