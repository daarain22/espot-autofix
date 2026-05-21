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
</RBHead>*/

#ifndef MCU_RB_SYSTEMTIMER_H
#define MCU_RB_SYSTEMTIMER_H
/*!
 * \rba_comp Mcu
 *  @{
 */

#include "rba_Reg.h"
#include "rba_BootCtrl.h"
#include "rba_BswSrv.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include RBA_REG_STM_H

#define Mcu_Rb_GetTIM0  STM0.TIM0
#define Mcu_Rb_GetTIM1  STM0.TIM1
#define Mcu_Rb_GetTIM2  STM0.TIM2
#define Mcu_Rb_GetTIM3  STM0.TIM3
#define Mcu_Rb_GetTIM4  STM0.TIM4
#define Mcu_Rb_GetTIM5  STM0.TIM5
#define Mcu_Rb_GetTIM6  STM0.TIM6

/* Number of ticks per time units */
#define MCU_RB_TICKS_PER_US_U32      (RBA_BootCtrl_GetFreq(F_STM) / 1000uL)
#define MCU_RB_TICKS_PER_MS_U32      (MCU_RB_TICKS_PER_US_U32 * 1000uL)
#define MCU_RB_TICKS_PER_S_U32       (MCU_RB_TICKS_PER_MS_U32 * 1000uL)

#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include RBA_REG_PIT1_H

#define Mcu_Rb_GetTIM0  ((uint32) (~PIT1.TIMER[0].CVAL                 ))
#define Mcu_Rb_GetTIM1  ((uint32)((Mcu_Rb_GetSysTime()>> 4uL) & 0xFFFFFFFFuL))
#define Mcu_Rb_GetTIM2  ((uint32)((Mcu_Rb_GetSysTime()>> 8uL) & 0xFFFFFFFFuL))
#define Mcu_Rb_GetTIM3  ((uint32)((Mcu_Rb_GetSysTime()>>12uL) & 0xFFFFFFFFuL))
#define Mcu_Rb_GetTIM4  ((uint32)((Mcu_Rb_GetSysTime()>>16uL) & 0xFFFFFFFFuL))
#define Mcu_Rb_GetTIM5  ((uint32)((Mcu_Rb_GetSysTime()>>20uL) & 0xFFFFFFFFuL))
#define Mcu_Rb_GetTIM6  ((uint32)((Mcu_Rb_GetSysTime()>>32uL) & 0xFFFFFFFFuL))

/* Number of ticks per time units */
#define MCU_RB_TICKS_PER_US_U32      (RBA_BootCtrl_GetFreq(F_PER_CLK) / 1000uL)
#define MCU_RB_TICKS_PER_MS_U32      (MCU_RB_TICKS_PER_US_U32 * 1000uL)
#define MCU_RB_TICKS_PER_S_U32       (MCU_RB_TICKS_PER_MS_U32 * 1000uL)

#else
#error "Machine family not supported"
#endif


/*!
 ***************************************************************************************************
 * \brief Read out a portion of the system timer (STM).
 *
 * \param[in]   TIMER    Can be TIM0..TIM6
 *
 * \return      Value of the specified SubTimer (32 bit)
 *
 * Read the specified 32bit sub-timer of the STM.
 * This is implemented as macro to be fast and use minimum ressources.
 *
 * \rba_example
 * \code
 * #include "Mcu.h"
 *
 * void main(void)
 * {
 *      uint32 Tim0Ticks_u32;
 *      Tim0Ticks_u32 = Mcu_GetSysTimePart(TIM0);
 * }
 * \endcode
 ***************************************************************************************************
 */
#define Mcu_Rb_GetSysTimePart(TIMER)        Mcu_Rb_Get##TIMER

/*!
 ***************************************************************************************************
 * \brief Read out the timer that is the basis for system ticks (TIM0).
 *
 * \return      Value of system tick timer
 *
 * This macro returns the 32bit system tick value that can be processed with the
 * MCU_RB_x_TO_TICKS and MCU_RB_TICKS_TO_x macros.
 *
 * \rba_example
 * \code
 * void main(void)
 * {
 *      uint32 SysTicks_u32;
 *      SysTicks_u32 = Mcu_Rb_GetSysTicks();
 * }
 * \endcode
 ***************************************************************************************************
 */
#define Mcu_Rb_GetSysTicks() Mcu_Rb_GetSysTimePart(TIM0)

/*
 ***************************************************************************************************
 * Conversion macros time <-> ticks.
 ***************************************************************************************************
 */

/*! Conversion macro us -> TIM0 ticks */
#define MCU_RB_US_TO_TIM0TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 0ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 0ULL))
/*! Conversion macro us -> TIM1 ticks */
#define MCU_RB_US_TO_TIM1TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 4ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 4ULL))
/*! Conversion macro us -> TIM2 ticks */
#define MCU_RB_US_TO_TIM2TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 8ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 8ULL))
/*! Conversion macro us -> TIM3 ticks */
#define MCU_RB_US_TO_TIM3TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 12ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 12ULL))
/*! Conversion macro us -> TIM4 ticks */
#define MCU_RB_US_TO_TIM4TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 16ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 16ULL))
/*! Conversion macro us -> TIM5 ticks */
#define MCU_RB_US_TO_TIM5TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 20ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 20ULL))
/*! Conversion macro us -> TIM6 ticks */
#define MCU_RB_US_TO_TIM6TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 32ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_US_U32) >> 32ULL))

/*! Conversion macro ms -> TIM0 ticks */
#define MCU_RB_MS_TO_TIM0TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 0ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 0ULL))
/*! Conversion macro ms -> TIM1 ticks */
#define MCU_RB_MS_TO_TIM1TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 4ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 4ULL))
/*! Conversion macro ms -> TIM2 ticks */
#define MCU_RB_MS_TO_TIM2TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 8ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 8ULL))
/*! Conversion macro ms -> TIM3 ticks */
#define MCU_RB_MS_TO_TIM3TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 12ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 12ULL))
/*! Conversion macro ms -> TIM4 ticks */
#define MCU_RB_MS_TO_TIM4TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 16ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 16ULL))
/*! Conversion macro ms -> TIM5 ticks */
#define MCU_RB_MS_TO_TIM5TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 20ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 20ULL))
/*! Conversion macro ms -> TIM6 ticks */
#define MCU_RB_MS_TO_TIM6TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 32ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_MS_U32) >> 32ULL))

/*! Conversion macro s -> TIM0 ticks */
#define MCU_RB_S_TO_TIM0TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 0ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 0ULL))
/*! Conversion macro s -> TIM1 ticks */
#define MCU_RB_S_TO_TIM1TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 4ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 4ULL))
/*! Conversion macro s -> TIM2 ticks */
#define MCU_RB_S_TO_TIM2TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 8ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 8ULL))
/*! Conversion macro s -> TIM3 ticks */
#define MCU_RB_S_TO_TIM3TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 12ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 12ULL))
/*! Conversion macro s -> TIM4 ticks */
#define MCU_RB_S_TO_TIM4TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 16ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 16ULL))
/*! Conversion macro s -> TIM5 ticks */
#define MCU_RB_S_TO_TIM5TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 20ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 20ULL))
/*! Conversion macro s -> TIM6 ticks */
#define MCU_RB_S_TO_TIM6TICKS(time)\
  (uint32)(((((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 32ULL) >= 0xFFFFFFFFULL) ? \
  0xFFFFFFFFULL \
  : (((rba_BswSrv_uint64)(time) * (rba_BswSrv_uint64)MCU_RB_TICKS_PER_S_U32) >> 32ULL))

/* define an internal macro for float division with saturation to MAXUINT32 */
#define MCU_RB_FDIV(a,b) ( (((a)/(b))  > (float32)MCU_Rb_MAXUINT32)  ? MCU_Rb_MAXUINT32 : (uint32)((a)/(b)) )

/*! Conversion macro TIM0 ticks -> us */
#define MCU_RB_TIM0TICKS_TO_US(ticks)\
  (((ticks) / MCU_RB_TICKS_PER_US_U32))
/*! Conversion macro TIM1 ticks -> us */
#define MCU_RB_TIM1TICKS_TO_US(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 16.0F, (float32)MCU_RB_TICKS_PER_US_U32))
/*! Conversion macro TIM2 ticks -> us */
#define MCU_RB_TIM2TICKS_TO_US(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 256.0F, (float32)MCU_RB_TICKS_PER_US_U32))
/*! Conversion macro TIM3 ticks -> us */
#define MCU_RB_TIM3TICKS_TO_US(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 4096.0F, (float32)MCU_RB_TICKS_PER_US_U32))
/*! Conversion macro TIM4 ticks -> us */
#define MCU_RB_TIM4TICKS_TO_US(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 65536.0F, (float32)MCU_RB_TICKS_PER_US_U32))
/*! Conversion macro TIM5 ticks -> us */
#define MCU_RB_TIM5TICKS_TO_US(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 1048576.0F, (float32)MCU_RB_TICKS_PER_US_U32))
/*! Conversion macro TIM6 ticks -> us */
#define MCU_RB_TIM6TICKS_TO_US(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 4294967296.0F, (float32)MCU_RB_TICKS_PER_US_U32))

/*! Conversion macro TIM0 ticks -> ms */
#define MCU_RB_TIM0TICKS_TO_MS(ticks)\
  (((ticks) / MCU_RB_TICKS_PER_MS_U32))
/*! Conversion macro TIM1 ticks -> ms */
#define MCU_RB_TIM1TICKS_TO_MS(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 16.0F, (float32)MCU_RB_TICKS_PER_MS_U32))
/*! Conversion macro TIM2 ticks -> ms */
#define MCU_RB_TIM2TICKS_TO_MS(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 256.0F, (float32)MCU_RB_TICKS_PER_MS_U32))
/*! Conversion macro TIM3 ticks -> ms */
#define MCU_RB_TIM3TICKS_TO_MS(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 4096.0F, (float32)MCU_RB_TICKS_PER_MS_U32))
/*! Conversion macro TIM4 ticks -> ms */
#define MCU_RB_TIM4TICKS_TO_MS(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 65536.0F, (float32)MCU_RB_TICKS_PER_MS_U32))
/*! Conversion macro TIM5 ticks -> ms */
#define MCU_RB_TIM5TICKS_TO_MS(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 1048576.0F, (float32)MCU_RB_TICKS_PER_MS_U32))
/*! Conversion macro TIM6 ticks -> ms */
#define MCU_RB_TIM6TICKS_TO_MS(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 4294967296.0F, (float32)MCU_RB_TICKS_PER_MS_U32))

/*! Conversion macro TIM0 ticks -> s */
#define MCU_RB_TIM0TICKS_TO_S(ticks)\
  (((ticks) / MCU_RB_TICKS_PER_S_U32))
/*! Conversion macro TIM1 ticks -> s */
#define MCU_RB_TIM1TICKS_TO_S(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 16.0F, (float32)MCU_RB_TICKS_PER_S_U32))
/*! Conversion macro TIM2 ticks -> s */
#define MCU_RB_TIM2TICKS_TO_S(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 256.0F, (float32)MCU_RB_TICKS_PER_S_U32))
/*! Conversion macro TIM3 ticks -> s */
#define MCU_RB_TIM3TICKS_TO_S(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 4096.0F, (float32)MCU_RB_TICKS_PER_S_U32))
/*! Conversion macro TIM4 ticks -> s */
#define MCU_RB_TIM4TICKS_TO_S(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 65536.0F, (float32)MCU_RB_TICKS_PER_S_U32))
/*! Conversion macro TIM5 ticks -> s */
#define MCU_RB_TIM5TICKS_TO_S(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 1048576.0F, (float32)MCU_RB_TICKS_PER_S_U32))
/*! Conversion macro TIM6 ticks -> s */
#define MCU_RB_TIM6TICKS_TO_S(ticks)\
  (MCU_RB_FDIV((float32)(ticks) * 4294967296.0F, (float32)MCU_RB_TICKS_PER_S_U32))

/* shorter names for TIM0 */
#define MCU_RB_US_TO_TICKS MCU_RB_US_TO_TIM0TICKS
#define MCU_RB_MS_TO_TICKS MCU_RB_MS_TO_TIM0TICKS
#define MCU_RB_S_TO_TICKS  MCU_RB_S_TO_TIM0TICKS
#define MCU_RB_TICKS_TO_US MCU_RB_TIM0TICKS_TO_US
#define MCU_RB_TICKS_TO_MS MCU_RB_TIM0TICKS_TO_MS
#define MCU_RB_TICKS_TO_S  MCU_RB_TIM0TICKS_TO_S

/* MCU_RB_SYSTEMTIMER_H */
#endif

/*! @} */
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
