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
 * rba_Mpu_rba_Memlay.h
 *
 *  Created on: 16.03.2015
 *      Author: sba1fe
 */

/*!
 * \rba_comp rba_Mpu
 *  @{
 */

#ifndef RBA_MPU_RBA_MEMLAY_H_
#define RBA_MPU_RBA_MEMLAY_H_

#include "Mcu.h"

# if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/* Start MemMap for default code */
# define RBA_MPU_START_SEC_DEFAULT_CODE
# include "rba_Mpu_MemMap.h"
/* ***************************** */

void rba_Mpu_EnableDataCache(void);
void rba_Mpu_EnableInstructionCache(void);

/* Stop MemMap for default code */
# define RBA_MPU_STOP_SEC_DEFAULT_CODE
# include "rba_Mpu_MemMap.h"
/* **************************** */

# endif


#endif /* RBA_MPU_RBA_MEMLAY_H_ */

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
