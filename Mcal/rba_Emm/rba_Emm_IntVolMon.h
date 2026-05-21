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

/*
 * rba_Emm_IntVolMon.h
 *
 *  Created on: 27.02.2014
 *      Author: sba1fe
 */

/*!
 * \rba_comp rba_Emm_IntVolMon
 *  @{
 */

#ifndef RBA_EMM_INTVOLMON_H_
#define RBA_EMM_INTVOLMON_H_

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/* LVD108 */
#define RBA_EMM_INTVOLMON_LVD108_P      0x00000080u      // PLL
#define RBA_EMM_INTVOLMON_LVD108_F      0x00000040u      // flash
#define RBA_EMM_INTVOLMON_LVD108_C      0x00000001u      // core

/* LVD114 */
#define RBA_EMM_INTVOLMON_LVD114_C      0x00000001u      // core

/* HVD140 */
#define RBA_EMM_INTVOLMON_HVD140_C      0x00000001u      // core
#define RBA_EMM_INTVOLMON_HVD140_F      0x00000040u      // flash

/* HVD145 */
#define RBA_EMM_INTVOLMON_HVD145_C      0x00000001u      // core
#define RBA_EMM_INTVOLMON_HVD145_F      0x00000040u      // flash

/* LVD280 */
#define RBA_EMM_INTVOLMON_LVD280_C      0x00000001u      // core
#define RBA_EMM_INTVOLMON_LVD280_EBI    0x00000008u      // EBI = external bus interface
#define RBA_EMM_INTVOLMON_LVD280_F      0x00000040u      // flash
#define RBA_EMM_INTVOLMON_LVD280_IM     0x00000100u      // IO Main
#define RBA_EMM_INTVOLMON_LVD280_IJ     0x00000200u      // IO JTAG
#define RBA_EMM_INTVOLMON_LVD280_IF     0x00000400u      // IO Flex
#define RBA_EMM_INTVOLMON_LVD280_IF2    0x00000800u      // IO Flex 2
#define RBA_EMM_INTVOLMON_LVD280_O      0x00004000u      // Oscillator

/* LVD300 */
#define RBA_EMM_INTVOLMON_LVD300_F      0x00000040u      // flash
#define RBA_EMM_INTVOLMON_LVD300_A      0x00008000u      // ADC

/* HVD360 */
#define RBA_EMM_INTVOLMON_HVD360_F      0x00000040u      // flash

/* LVD360 */
#define RBA_EMM_INTVOLMON_LVD360_IM     0x00000100u      // IO Main

/* LVD400 */
#define RBA_EMM_INTVOLMON_LVD400_IM     0x00000100u      // IO Main
#define RBA_EMM_INTVOLMON_LVD400_A      0x00008000u      // ADC

/* LVD600 */
#define RBA_EMM_INTVOLMON_HVD600_C      0x00000001u      // PMC = power management controller
#define RBA_EMM_INTVOLMON_HVD600_A      0x00008000u      // ADC

/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
#endif
/* ************************************** */


#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

/* (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ************************************** */

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/* common functions */
extern void rba_Emm_IntVolMon_Init(void);

/* Stop MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

#endif /* RBA_EMM_INTVOLMON_H_ */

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
