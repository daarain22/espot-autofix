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

#ifndef _SRVX_CONTROL_H
#define _SRVX_CONTROL_H


/* Debounce element *************************/

/* SrvX_DebounceBooleanParam_t: Parameter struct for SrvX_DebounceBoolean_B service.              */
/* Contains the times for Low and High transition.                                                */
typedef struct
{
    uint16 TimeHighLow_C;         /* Time for a High to Low transition                            */
    uint16 TimeLowHigh_C;         /* Time for a Low to High transition                            */
} SrvX_DebounceBooleanParam_t;


/* SrvX_DebounceBooleanState_t: struct for SrvX_DebounceBoolean_B service.                        */
/* Saves the internal state and the software timers that are needed for debouncing.               */
typedef struct
{
    sint32 Timer;                 /* Timer for internal state                                     */
    bool   XOld;                  /* Old input value from last call                               */
} SrvX_DebounceBooleanState_t;


/*
 **********************************************************************************************************************
 *
 *
 *
 * DEBOUNCE
 *
 *
 *
 **********************************************************************************************************************
 */

/* SRVX_DEBOUNCEBOOLEANINIT_LOCATION *********************************************************************************/
#if (SRVX_DEBOUNCEBOOLEANINIT_LOCATION == SRVX_LOCATION_CACHED)

    extern void SrvX_DebounceBooleanInit(SrvX_DebounceBooleanState_t * const State_cpst, bool X_b);

#elif (SRVX_DEBOUNCEBOOLEANINIT_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_DebounceBooleanInit SrvX_DebounceBooleanInit_inline

#elif (SRVX_DEBOUNCEBOOLEANINIT_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvX_DebounceBooleanInit(SrvX_DebounceBooleanState_t * const State_cpst,
                                                               bool X_b));
#else
    #error >>>> 'Configuration for SrvX_DebounceBooleanInit is not supported'

/* SRVX_DEBOUNCEBOOLEANINIT_LOCATION */
#endif


/* SRVX_DEBOUNCEBOOLEANSETPARAM_LOCATION *****************************************************************************/
#if (SRVX_DEBOUNCEBOOLEANSETPARAM_LOCATION == SRVX_LOCATION_CACHED)

    extern void SrvX_DebounceBooleanSetParam(SrvX_DebounceBooleanParam_t * const Param_cpcst,
                                             uint16 TimeHighLow_u16, uint16 TimeLowHigh_u16);

#elif (SRVX_DEBOUNCEBOOLEANSETPARAM_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_DebounceBooleanSetParam SrvX_DebounceBooleanSetParam_inline

#elif (SRVX_DEBOUNCEBOOLEANSETPARAM_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvX_DebounceBooleanSetParam(SrvX_DebounceBooleanParam_t * const Param_cpcst,
                                                                   uint16 TimeHighLow_u16, uint16 TimeLowHigh_u16));
#else
    #error >>>> 'Configuration for SrvX_DebounceBooleanSetParam is not supported'

/* SRVX_DEBOUNCEBOOLEANSETPARAM_LOCATION */
#endif


/* SRVX_DEBOUNCEBOOLEAN_B_LOCATION ***********************************************************************************/
#if   (SRVX_DEBOUNCEBOOLEAN_B_LOCATION == SRVX_LOCATION_CACHED)

    extern bool SrvX_DebounceBoolean_B(bool X_b, SrvX_DebounceBooleanState_t * const State_cpst,
                                       const SrvX_DebounceBooleanParam_t * const Param_cpcst, sint32 dT_s32);

#elif (SRVX_DEBOUNCEBOOLEAN_B_LOCATION == SRVX_LOCATION_INLINE)

    #error >>>> 'The function SrvX_DebounceBoolean_B can\'t be inlined: Configuration not supported'

#elif (SRVX_DEBOUNCEBOOLEAN_B_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvX_DebounceBoolean_B(bool X_b,
                                                             SrvX_DebounceBooleanState_t * const State_cpst,
                                                             const SrvX_DebounceBooleanParam_t * const Param_cpcst,
                                                             sint32 dT_s32));

#else
    #error >>>> 'Configuration for SrvX_DebounceBoolean_B not supported'

/* SRVX_DEBOUNCEBOOLEAN_B_LOCATION */
#endif


/*
 **********************************************************************************************************************
 *
 *
 *
 * TURN ON / OFF DELAY
 *
 *
 *
 **********************************************************************************************************************
 */

/* SRVX_TRNONDLYBOOLEAN_B_LOCATION ***********************************************************************************/
#if (SRVX_TRNONDLYBOOLEAN_B_LOCATION == SRVX_LOCATION_CACHED)

    extern bool SrvX_TrnOnDlyBoolean_B(bool Signal_b, sint32 * const Time_cps32, sint32 DelayTime_s32, sint32 dT_s32);

#elif (SRVX_TRNONDLYBOOLEAN_B_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_TrnOnDlyBoolean_B SrvX_TrnOnDlyBoolean_B_inline

#elif (SRVX_TRNONDLYBOOLEAN_B_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvX_TrnOnDlyBoolean_B(bool Signal_b, sint32 * const Time_cps32,
                                                             sint32 DelayTime_s32, sint32 dT_s32));

#else
    #error >>>> 'Configuration for SrvX_TrnOnDlyBoolean_B is not supported'

/* SRVX_TRNONDLYBOOLEAN_B_LOCATION */
#endif


/* SRVX_TRNONDLYBOOLEANINIT_LOCATION *********************************************************************************/
#if (SRVX_TRNONDLYBOOLEANINIT_LOCATION == SRVX_LOCATION_CACHED)

    extern void SrvX_TrnOnDlyBooleanInit(sint32 * const Time_cps32);

#elif (SRVX_TRNONDLYBOOLEANINIT_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_TrnOnDlyBooleanInit SrvX_TrnOnDlyBooleanInit_inline

#elif (SRVX_TRNONDLYBOOLEANINIT_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvX_TrnOnDlyBooleanInit(sint32 * const Time_cps32));

#else
    #error >>>> 'Configuration for SrvX_TrnOnDlyBooleanInit is not supported'

/* SRVX_TRNONDLYBOOLEANINIT_LOCATION */
#endif


/* SRVX_TRNOFFDLYBOOLEAN_B_LOCATION **********************************************************************************/
#if (SRVX_TRNOFFDLYBOOLEAN_B_LOCATION == SRVX_LOCATION_CACHED)

    extern bool SrvX_TrnOffDlyBoolean_B(bool Signal_b, sint32 * const Time_cps32, sint32 DelayTime_s32, sint32 dT_s32);

#elif (SRVX_TRNOFFDLYBOOLEAN_B_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_TrnOffDlyBoolean_B SrvX_TrnOffDlyBoolean_B_inline

#elif (SRVX_TRNOFFDLYBOOLEAN_B_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern bool SrvX_TrnOffDlyBoolean_B(bool Signal_b, sint32 * const Time_cps32,
                                                              sint32 DelayTime_s32, sint32 dT_s32));

#else
    #error >>>> 'Configuration for SrvX_TrnOffDlyBoolean_B is not supported'

/* SRVX_TRNOFFDLYBOOLEAN_B_LOCATION */
#endif


/* SRVX_TRNOFFDLYBOOLEANINIT_LOCATION ********************************************************************************/
#if (SRVX_TRNOFFDLYBOOLEANINIT_LOCATION == SRVX_LOCATION_CACHED)

    extern void SrvX_TrnOffDlyBooleanInit(sint32 * const Time_cps32);

#elif (SRVX_TRNOFFDLYBOOLEANINIT_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_TrnOffDlyBooleanInit SrvX_TrnOffDlyBooleanInit_inline

#elif (SRVX_TRNOFFDLYBOOLEANINIT_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvX_TrnOffDlyBooleanInit(sint32 * const Time_cps32));

#else
    #error >>>> 'Configuration for SrvX_TrnOffDlyBooleanInit is not supported'

/* SRVX_TRNOFFDLYBOOLEANINIT_LOCATION */
#endif



/* _SRVX_CONTROL_H */
#endif
