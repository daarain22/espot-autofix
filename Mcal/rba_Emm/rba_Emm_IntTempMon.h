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

/*!
 * \rba_comp rba_Emm_IntTempMon
 *  @{
 */

/*
 * rba_Emm_IntTempMon.h
 *
 *  Created on: 02.04.2014
 *      Author: sba1fe
 */

#ifndef RBA_EMM_INTTEMPMON_H_
#define RBA_EMM_INTTEMPMON_H_

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************** */

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#define RBA_EMM_INTTEMPMON_TEMP0    0x00000001u
#define RBA_EMM_INTTEMPMON_TEMP2    0x00000004u
#define RBA_EMM_INTTEMPMON_TEMP3    0x00000008u

#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

extern void rba_Emm_IntTempMonTriggerMeasurement(void);

/* #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ****************************************** */

/* common functions */
extern void rba_Emm_IntTempMon_Init(void);

/* Stop MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************* */

#endif /* RBA_EMM_INTTEMPMON_H_ */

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
