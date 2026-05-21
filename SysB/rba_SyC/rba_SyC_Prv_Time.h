/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


#ifndef RBA_SYC_PRV_TIME_CFG_H_
#define RBA_SYC_PRV_TIME_CFG_H_

#include "rba_SyC_Environment_Cfg.h"

#include "rba_SyC_Time.h"
/* mapping of APIs providing time to internal used symbols */

#include "Mcu.h"
#include "rba_Reset.h"


#ifndef RBA_SYC_TIME_USE_32BIT

#include "Efx.h" // 64 bit division


#define RBA_SYC_TIME_RESOLUTION 10

#define rba_SyC_Time_GetTicks()                         (rba_SyC_Time_Ticks_t)(Mcu_Rb_GetSysTime())
#define rba_SyC_Time_GetTicksSinceLastReset()           (rba_SyC_Time_Ticks_t)(Mcu_Rb_GetSysTime() - rba_Reset_ApplEnv_st.TiStampCurr_u64)

#define rba_SyC_Time_ConvertTicksTo10Ms(X)              (rba_SyC_Time_10ms_t)(Efx_Div_s64u32_u32((Efx_sint64)(X), (uint32)(MCU_RB_TICKS_PER_MS_U32 * (uint32)10)))
#define rba_SyC_Time_ConvertMsToTicks(X)                (rba_SyC_Time_Ticks_t)((rba_BswSrv_uint64)(X) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32)


/* high resolution time e.g. for boot time measurement */
typedef rba_BswSrv_uint64                               rba_SyC_Time_HiRes_Ticks_t;
typedef uint32                                          rba_SyC_Time_HiRes_1us_t;       //resolution: 1us;  overflow after < 1 day !!

#define rba_SyC_Time_HiRes_GetTicks()                   (rba_SyC_Time_HiRes_Ticks_t)(Mcu_Rb_GetSysTime())
#define rba_SyC_Time_HiRes_GetTicksSinceLastReset()     (rba_SyC_Time_HiRes_Ticks_t)(Mcu_Rb_GetSysTime() - rba_Reset_ApplEnv_st.TiStampCurr_u64)

#define rba_SyC_Time_HiRes_ConvertTicksTo1Us(X)         (rba_SyC_Time_HiRes_1us_t)(Efx_Div_s64u32_u32((Efx_sint64)(X), (uint32)(MCU_RB_TICKS_PER_US_U32)))


#else


/* see Mcu documentation for possibilities */
/* MISRA RULE 19.16 VIOLATION: branch only active for testing purposes */
#warning 32 bit timers can overflow too early or can have a too low resolution
/* MISRA RULE 19.16 VIOLATION: branch only active for testing purposes */
#warning e.g. on JDP @ 80 MHz system can only be in drive for 40 days! -> switch to 64 bit implementation if possible


#define RBA_SYC_TIME_RESOLUTION 10

#define rba_SyC_Time_GetTicks()                         (rba_SyC_Time_Ticks_t)(Mcu_Rb_GetTIM4)
#define rba_SyC_Time_GetTicksSinceLastReset()           (rba_SyC_Time_Ticks_t)(Mcu_Rb_GetTIM4 - (rba_Reset_ApplEnv_st.TiStampCurr_u64 >> 16))

#define rba_SyC_Time_ConvertTicksTo10Ms(X)              (rba_SyC_Time_10ms_t)(MCU_RB_TIM4TICKS_TO_MS((X) / 10))
#define rba_SyC_Time_ConvertMsToTicks(X)                (rba_SyC_Time_Ticks_t)(MCU_RB_MS_TO_TIM4TICKS((X)))

/* high resolution time e.g. for boot time measurement */
typedef uint32 rba_SyC_Time_HiRes_Ticks_t;              // with TIM1@80MHz: resolution: 200ns; overflow after approx. 14 min.
typedef uint32 rba_SyC_Time_HiRes_1us_t;                //resolution: 1us;  overflow after approx 71,5 min !!

#define rba_SyC_Time_HiRes_GetTicks()                  (rba_SyC_Time_HiRes_Ticks_t)(Mcu_Rb_GetTIM1)
#define rba_SyC_Time_HiRes_GetTicksSinceLastReset()    (rba_SyC_Time_HiRes_Ticks_t)(Mcu_Rb_GetTIM1 - (rba_Reset_ApplEnv_st.TiStampCurr_u64 >> 4))

#define rba_SyC_Time_HiRes_ConvertTicksTo1Us(X)        (rba_SyC_Time_HiRes_1us_t)(MCU_RB_TIM1TICKS_TO_US(X))

#endif

/* RBA_SYC_TIME_CFG_H_ */
#endif


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
