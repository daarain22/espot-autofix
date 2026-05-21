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
 * rba_Emm_Prv_IntTempMon.h
 *
 *  Created on: 03.04.2014
 *      Author: sba1fe
 */

#ifndef RBA_EMM_PRV_INTTEMPMON_H_
#define RBA_EMM_PRV_INTTEMPMON_H_

/* Start MemMap for slow code */
#define RBA_EMM_START_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************** */

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

void rba_Emm_IntTempMon_Disable(void);

#endif

/* common functions */
void rba_Emm_SetIntTempMonCfg(void);
void rba_Emm_IntTempMonCreateError(void);

/* Stop MemMap for slow code */
#define RBA_EMM_STOP_SEC_SLOW_CODE
#include "rba_Emm_MemMap.h"
/* ************************* */

#endif /* RBA_EMM_PRV_INTTEMPMON_H_ */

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
