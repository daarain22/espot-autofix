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
 * rba_Mpu_rba_Etks.h
 *
 *  Created on: 18.11.2014
 *      Author: sba1fe
 */

/*!
 * \rba_comp rba_Mpu
 *  @{
 */

#ifndef RBA_MPU_RBA_ETKS_H_
#define RBA_MPU_RBA_ETKS_H_

#include "Mcu.h"

# if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/* Start MemMap for default code */
# define RBA_MPU_START_SEC_DEFAULT_CODE
# include "rba_Mpu_MemMap.h"
/* ***************************** */

void rba_Mpu_DisableCrossbarMpu(void);

/* Stop MemMap for default code */
# define RBA_MPU_STOP_SEC_DEFAULT_CODE
# include "rba_Mpu_MemMap.h"
/* **************************** */

/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
# endif
/* ************************************** */

/* RBA_MPU_RBA_ETKS_H_ */
#endif
/* ******************* */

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
